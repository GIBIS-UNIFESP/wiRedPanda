// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/IC/Tests/TestLevel5ModuloCounter4bit.h"

#include <QFile>
#include <QFileInfo>

#include "App/Core/Common.h"
#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Element/GraphicElements/Led.h"
#include "App/Element/IC.h"
#include "Tests/Common/TestUtils.h"
#include "Tests/Integration/IC/Tests/CpuTestUtils.h"

using TestUtils::clockCycle;
using TestUtils::inputStatus;
using TestUtils::readMultiBitOutput;
using CPUTestUtils::loadBuildingBlockIC;

struct ModuloCounter4bitFixture {
    std::unique_ptr<WorkSpace> workspace;
    IC *ic = nullptr;
    InputSwitch *clk = nullptr;
    InputSwitch *reset = nullptr;
    InputSwitch *moduloIn[4] = {};
    Led *counterOut[4] = {};
    Led *overflowOut = nullptr;
    Simulation *sim = nullptr;

    bool build()
    {
        workspace = std::make_unique<WorkSpace>();
        CircuitBuilder builder(workspace->scene());

        clk = new InputSwitch();
        reset = new InputSwitch();
        builder.add(clk, reset);

        ic = loadBuildingBlockIC("level5_modulo_counter_4bit.panda");
        builder.add(ic);

        builder.connect(clk, 0, ic, "Clock");
        builder.connect(reset, 0, ic, "Reset");

        for (int i = 0; i < 4; ++i) {
            moduloIn[i] = new InputSwitch();
            counterOut[i] = new Led();
            builder.add(moduloIn[i], counterOut[i]);
            builder.connect(moduloIn[i], 0, ic, QString("Modulo[%1]").arg(i));
            builder.connect(ic, QString("Q[%1]").arg(i), counterOut[i], 0);
        }
        overflowOut = new Led();
        builder.add(overflowOut);
        builder.connect(ic, "Overflow", overflowOut, 0);

        sim = builder.initSimulation();
        sim->update();
        return true;
    }

    void setModulo(int modulo)
    {
        for (int i = 0; i < 4; ++i) {
            moduloIn[i]->setOn((modulo >> i) & 1);
        }
        sim->update();
    }

    void resetCounter()
    {
        clk->setOn(false);
        reset->setOn(true);
        sim->update();
        reset->setOn(false);
        sim->update();
    }

    int readValue()
    {
        return readMultiBitOutput(QVector<GraphicElement *>({
            counterOut[0], counterOut[1], counterOut[2], counterOut[3]
        })) & 0xF;
    }
};

static std::unique_ptr<ModuloCounter4bitFixture> s_level5ModuloCounter4bit;

void TestLevel5ModuloCounter4Bit::initTestCase()
{
    s_level5ModuloCounter4bit = std::make_unique<ModuloCounter4bitFixture>();
    QVERIFY(s_level5ModuloCounter4bit->build());
}

void TestLevel5ModuloCounter4Bit::cleanupTestCase()
{
    s_level5ModuloCounter4bit.reset();
}

void TestLevel5ModuloCounter4Bit::cleanup()
{
    if (s_level5ModuloCounter4bit && s_level5ModuloCounter4bit->sim) {
        s_level5ModuloCounter4bit->sim->restart();
        s_level5ModuloCounter4bit->sim->update();
    }
}

void TestLevel5ModuloCounter4Bit::testModuloCounter_data()
{
    QTest::addColumn<int>("modulo");

    for (int modulo = 0; modulo < 16; ++modulo) {
        QTest::addRow("modulo %d", modulo) << modulo;
    }
}

// Two full periods for every Modulo value. 0 stands for 16.
void TestLevel5ModuloCounter4Bit::testModuloCounter()
{
    QFETCH(int, modulo);

    auto &f = *s_level5ModuloCounter4bit;
    const int period = (modulo == 0) ? 16 : modulo;

    f.setModulo(modulo);
    f.resetCounter();
    for (int cycle = 0; cycle <= 2 * period; ++cycle) {
        QCOMPARE(f.readValue(), cycle % period);
        QCOMPARE(inputStatus(f.overflowOut), cycle % period == period - 1);
        clockCycle(f.sim, f.clk);
    }
}

// Lowering Modulo to the current count or below must wrap on the next clock, not
// let the counter run on to 15.
void TestLevel5ModuloCounter4Bit::testModuloLoweredBelowCount()
{
    auto &f = *s_level5ModuloCounter4bit;

    for (int modulo = 1; modulo <= 12; ++modulo) {
        f.setModulo(0);
        f.resetCounter();
        for (int i = 0; i < 12; ++i) {
            clockCycle(f.sim, f.clk);
        }
        QCOMPARE(f.readValue(), 12);

        f.setModulo(modulo);
        QCOMPARE(f.readValue(), 12);
        QVERIFY(inputStatus(f.overflowOut));
        clockCycle(f.sim, f.clk);
        QCOMPARE(f.readValue(), 0);
    }
}

void TestLevel5ModuloCounter4Bit::testReset()
{
    auto &f = *s_level5ModuloCounter4bit;

    f.setModulo(10);
    f.resetCounter();
    for (int i = 0; i < 7; ++i) {
        clockCycle(f.sim, f.clk);
    }
    QCOMPARE(f.readValue(), 7);

    // Asynchronous, and held for as long as it is asserted.
    f.reset->setOn(true);
    f.sim->update();
    QCOMPARE(f.readValue(), 0);
    clockCycle(f.sim, f.clk);
    QCOMPARE(f.readValue(), 0);
    f.reset->setOn(false);
    f.sim->update();
    clockCycle(f.sim, f.clk);
    QCOMPARE(f.readValue(), 1);
}
