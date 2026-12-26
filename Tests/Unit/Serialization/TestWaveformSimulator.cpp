// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Serialization/TestWaveformSimulator.h"

#include <QTemporaryDir>

#include "App/BeWavedDolphin/DolphinModelBuilder.h"
#include "App/BeWavedDolphin/WaveformSimulator.h"
#include "App/Element/GraphicElements/DFlipFlop.h"
#include "App/Element/GraphicElements/InputRotary.h"
#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Element/GraphicElements/Led.h"
#include "App/Element/IC.h"
#include "App/Scene/Workspace.h"
#include "App/Simulation/Simulation.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/TestUtils.h"

void TestWaveformSimulator::testCaptureAndRestoreSinglePortInputs()
{
    InputSwitch sw1;
    sw1.setOn(true);
    InputSwitch sw2;
    sw2.setOn(false);
    QVector<GraphicElementInput *> inputs{&sw1, &sw2};

    const auto saved = WaveformSimulator::captureInputs(inputs, 2);
    QCOMPARE(saved.size(), 2);

    // Flip both away from their captured state before restoring.
    sw1.setOn(false);
    sw2.setOn(true);

    WaveformSimulator::restoreInputs(inputs, saved);

    QCOMPARE(sw1.outputPort(0)->status(), Status::Active);
    QCOMPARE(sw2.outputPort(0)->status(), Status::Inactive);
}

void TestWaveformSimulator::testCaptureAndRestoreMultiPortInput()
{
    // InputRotary exposes multiple output ports, exercising restoreInputs()'s
    // per-port setOn(value, port) path (single-port inputs only ever use port 0).
    InputRotary rotary;
    QVERIFY2(rotary.outputSize() > 1, "InputRotary should have more than one output port by default");
    QVector<GraphicElementInput *> inputs{&rotary};

    const auto saved = WaveformSimulator::captureInputs(inputs, rotary.outputSize());
    QCOMPARE(saved.size(), rotary.outputSize());

    // Flip every port away from its captured state.
    for (int port = 0; port < rotary.outputSize(); ++port) {
        rotary.setOn(rotary.outputPort(port)->status() != Status::Active, port);
    }

    WaveformSimulator::restoreInputs(inputs, saved);

    for (int port = 0; port < rotary.outputSize(); ++port) {
        QCOMPARE(rotary.outputPort(port)->status(), saved.at(port));
    }
}

void TestWaveformSimulator::testRestorePreservesNonDefiniteStatus()
{
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());
    auto *sw = new InputSwitch();
    builder.add(sw);

    // A port that has never been driven reads Unknown -- the state captureInputs() would see for
    // an input added but not yet simulated.
    sw->outputPort(0)->setStatus(Status::Unknown);

    const QVector<GraphicElementInput *> inputs{sw};
    const auto saved = WaveformSimulator::captureInputs(inputs, 1);
    QCOMPARE(saved.size(), 1);
    QCOMPARE(saved.at(0), Status::Unknown);

    // Whatever the sweep left behind:
    sw->setOn(true);
    QCOMPARE(sw->outputPort(0)->status(), Status::Active);

    WaveformSimulator::restoreInputs(inputs, saved);
    QVERIFY2(sw->outputPort(0)->status() == Status::Unknown,
             "an undefined input port must be restored undefined, not driven HIGH");
}

void TestWaveformSimulator::testSweepStartsFreshAndLeavesTheCircuitAlone_data()
{
    QTest::addColumn<bool>("insideIC");
    QTest::newRow("in the scene") << false;
    QTest::newRow("in an IC") << true;
}

void TestWaveformSimulator::testSweepStartsFreshAndLeavesTheCircuitAlone()
{
    QFETCH(bool, insideIC);

    // A D flip-flop between two switches and an LED: the element itself, or an IC made of the same circuit
    struct Circuit {
        InputSwitch *clock = new InputSwitch();
        InputSwitch *data = new InputSwitch();
        Led *led = new Led();
    };
    const auto build = [](Scene *scene, GraphicElement *flipFlop, const int clockPin, const int dataPin) {
        const Circuit circuit;
        circuit.clock->setLabel("Clock");
        circuit.data->setLabel("D");
        circuit.data->setPos(0, 100);
        circuit.led->setLabel("Q");
        CircuitBuilder builder(scene);
        builder.add(circuit.clock, circuit.data, circuit.led, flipFlop);
        builder.connect(circuit.clock, 0, flipFlop, clockPin);
        builder.connect(circuit.data, 0, flipFlop, dataPin);
        builder.connect(flipFlop, 0, circuit.led, 0);
        return circuit;
    };

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    auto *scene = workspace.scene();
    Circuit circuit{nullptr, nullptr, nullptr};
    if (insideIC) {
        const QString file = dir.filePath("chip.panda");
        WorkSpace definition;
        build(definition.scene(), new DFlipFlop(), 1, 0);
        definition.save(file);
        auto *ic = new IC();
        ic->loadFile(file, dir.path());
        const bool clockIsFirst = (ic->inputPort(0)->name() == "Clock");
        circuit = build(scene, ic, clockIsFirst ? 0 : 1, clockIsFirst ? 1 : 0);
    } else {
        circuit = build(scene, new DFlipFlop(), 1, 0);
    }

    // The live circuit holds Q = 1, with the clock high and D back at 0
    auto *sim = scene->simulation();
    circuit.data->setOn(true);
    sim->update();
    circuit.clock->setOn(true);
    sim->update();
    circuit.data->setOn(false);
    sim->update();
    QCOMPARE(circuit.led->inputPort(0)->status(), Status::Active);

    // The clock starts high, with D = 1: no edge, so Q is 0 until the clock rises in the third column
    const QHash<QString, QString> waves{{"Clock", "1010"}, {"D", "1110"}};
    const auto table = DolphinModelBuilder::collect(scene);
    const auto saved = WaveformSimulator::captureInputs(table.inputs, table.inputPorts);
    QString q(4, '-');
    WaveformSimulator(scene, sim).sweep(table.rows, 4,
        [&](const int row, const int column) { return waves.value(table.rows.at(row).label).at(column) == '1'; },
        [&](const int, const int column, const int value) { q[column] = QChar('0' + value); });
    WaveformSimulator::restoreInputs(table.inputs, saved);
    QCOMPARE(q, QString("0011"));

    // The live circuit still holds, and its clock, low as the sweep ended, did not rise
    sim->update();
    QCOMPARE(circuit.led->inputPort(0)->status(), Status::Active);
    circuit.clock->setOn(false);
    sim->update();
    QCOMPARE(circuit.led->inputPort(0)->status(), Status::Active);
    circuit.clock->setOn(true);
    sim->update();
    QCOMPARE(circuit.led->inputPort(0)->status(), Status::Inactive);
}
