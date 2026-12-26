// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/IC/Tests/TestLevel4ShiftRegisterSipo.h"

#include <QFile>
#include <QFileInfo>

#include "App/Core/Common.h"
#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Element/GraphicElements/Led.h"
#include "App/Element/IC.h"
#include "Tests/Common/TestUtils.h"
#include "Tests/Integration/IC/Tests/CpuTestUtils.h"

using TestUtils::clockCycle;
using TestUtils::readMultiBitOutput;
using CPUTestUtils::loadBuildingBlockIC;

struct ShiftRegisterSipoFixture {
    std::unique_ptr<WorkSpace> workspace;
    IC *ic = nullptr;
    InputSwitch *clk = nullptr, *serialIn = nullptr;
    Led *dataOut[4] = {};
    Simulation *sim = nullptr;

    bool build()
    {
        workspace = std::make_unique<WorkSpace>();
        CircuitBuilder builder(workspace->scene());

        clk = new InputSwitch();
        serialIn = new InputSwitch();
        builder.add(clk, serialIn);

        ic = loadBuildingBlockIC("level4_shift_register_sipo.panda");
        builder.add(ic);

        builder.connect(clk, 0, ic, "Clock");
        builder.connect(serialIn, 0, ic, "SerialIn");

        for (int i = 0; i < 4; ++i) {
            dataOut[i] = new Led();
            builder.add(dataOut[i]);
            builder.connect(ic, QString("Q[%1]").arg(i), dataOut[i], 0);
        }

        sim = builder.initSimulation();
        sim->update();
        return true;
    }
};

static std::unique_ptr<ShiftRegisterSipoFixture> s_level4ShiftRegisterSipo;

void TestLevel4ShiftRegisterSIPO::initTestCase()
{
    s_level4ShiftRegisterSipo = std::make_unique<ShiftRegisterSipoFixture>();
    QVERIFY(s_level4ShiftRegisterSipo->build());
}

void TestLevel4ShiftRegisterSIPO::cleanupTestCase()
{
    s_level4ShiftRegisterSipo.reset();
}

void TestLevel4ShiftRegisterSIPO::cleanup()
{
    if (s_level4ShiftRegisterSipo && s_level4ShiftRegisterSipo->sim) {
        s_level4ShiftRegisterSipo->sim->restart();
        s_level4ShiftRegisterSipo->sim->update();
    }
}

void TestLevel4ShiftRegisterSIPO::testShiftRegisterSIPO_data()
{
    QTest::addColumn<QVector<bool>>("shiftInSequence");  // Bits to shift in
    QTest::addColumn<int>("expectedOutput");             // Expected parallel output

    // Each clock moves every bit one position up, so after four clocks the first
    // bit in is Q3 (MSB) and the last one is Q0 (LSB).

    QTest::newRow("shift in 0001") << QVector<bool>({false, false, false, true}) << 0x1;

    QTest::newRow("shift in 1000") << QVector<bool>({true, false, false, false}) << 0x8;

    QTest::newRow("shift in 0101") << QVector<bool>({false, true, false, true}) << 0x5;

    QTest::newRow("shift in 1010") << QVector<bool>({true, false, true, false}) << 0xA;

    QTest::newRow("shift in 1111") << QVector<bool>({true, true, true, true}) << 0xF;

    QTest::newRow("shift in 0000") << QVector<bool>({false, false, false, false}) << 0x0;
}

void TestLevel4ShiftRegisterSIPO::testShiftRegisterSIPO()
{
    QFETCH(QVector<bool>, shiftInSequence);
    QFETCH(int, expectedOutput);

    auto &f = *s_level4ShiftRegisterSipo;

    f.clk->setOn(false);
    f.sim->update();

    for (int bit = 0; bit < shiftInSequence.size(); ++bit) {
        f.serialIn->setOn(shiftInSequence[bit]);
        f.sim->update();
        clockCycle(f.sim, f.clk);
    }

    int result = readMultiBitOutput(QVector<GraphicElement *>({
        f.dataOut[0], f.dataOut[1], f.dataOut[2], f.dataOut[3]
    }));

    QCOMPARE(result, expectedOutput);
}
