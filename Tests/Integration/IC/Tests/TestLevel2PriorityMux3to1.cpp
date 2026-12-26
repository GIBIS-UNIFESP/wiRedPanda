// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/IC/Tests/TestLevel2PriorityMux3to1.h"

#include "App/Core/Common.h"
#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Element/GraphicElements/Led.h"
#include "App/Element/IC.h"
#include "App/Scene/Workspace.h"
#include "Tests/Common/TestUtils.h"
#include "Tests/Integration/IC/Tests/CpuTestUtils.h"

using TestUtils::inputStatus;
using CPUTestUtils::loadBuildingBlockIC;

struct PriorityMux3to1Fixture {
    std::unique_ptr<WorkSpace> workspace;
    IC *ic = nullptr;
    InputSwitch *data[3] = {};
    InputSwitch *sel[2] = {};
    Led *output = nullptr;
    Simulation *sim = nullptr;

    bool build()
    {
        workspace = std::make_unique<WorkSpace>();
        CircuitBuilder builder(workspace->scene());

        for (int i = 0; i < 3; ++i) {
            data[i] = new InputSwitch();
            builder.add(data[i]);
        }
        for (int i = 0; i < 2; ++i) {
            sel[i] = new InputSwitch();
            builder.add(sel[i]);
        }
        output = new Led();
        builder.add(output);

        ic = loadBuildingBlockIC("level2_priority_mux_3to1.panda");
        builder.add(ic);

        for (int i = 0; i < 3; ++i) {
            builder.connect(data[i], 0, ic, QString("Data[%1]").arg(i));
        }
        for (int i = 0; i < 2; ++i) {
            builder.connect(sel[i], 0, ic, QString("Sel[%1]").arg(i));
        }
        builder.connect(ic, "Out", output, 0);

        sim = builder.initSimulation();
        sim->update();
        return true;
    }
};

static std::unique_ptr<PriorityMux3to1Fixture> s_level2PriorityMux3to1;

void TestLevel2PriorityMUX3To1::initTestCase()
{
    s_level2PriorityMux3to1 = std::make_unique<PriorityMux3to1Fixture>();
    QVERIFY(s_level2PriorityMux3to1->build());
}

void TestLevel2PriorityMUX3To1::cleanupTestCase()
{
    s_level2PriorityMux3to1.reset();
}

void TestLevel2PriorityMUX3To1::cleanup()
{
    if (s_level2PriorityMux3to1 && s_level2PriorityMux3to1->sim) {
        s_level2PriorityMux3to1->sim->restart();
        s_level2PriorityMux3to1->sim->update();
    }
}

void TestLevel2PriorityMUX3To1::testPriorityMux3to1()
{
    // output = sel0 ? data0 : (sel1 ? data1 : data2), for every input combination
    auto &f = *s_level2PriorityMux3to1;

    for (int value = 0; value < 32; ++value) {
        for (int i = 0; i < 3; ++i) {
            f.data[i]->setOn((value >> i) & 1);
        }
        const bool sel0 = (value >> 3) & 1;
        const bool sel1 = (value >> 4) & 1;
        f.sel[0]->setOn(sel0);
        f.sel[1]->setOn(sel1);
        f.sim->update();

        const int selected = sel0 ? 0 : (sel1 ? 1 : 2);
        QCOMPARE(inputStatus(f.output), ((value >> selected) & 1) != 0);
    }
}
