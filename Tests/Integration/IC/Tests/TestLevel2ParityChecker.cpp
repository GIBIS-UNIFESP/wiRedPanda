// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/IC/Tests/TestLevel2ParityChecker.h"

#include <QtAlgorithms>

#include "App/Core/Common.h"
#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Element/GraphicElements/Led.h"
#include "App/Element/IC.h"
#include "App/Scene/Workspace.h"
#include "Tests/Common/TestUtils.h"
#include "Tests/Integration/IC/Tests/CpuTestUtils.h"

using TestUtils::inputStatus;
using CPUTestUtils::loadBuildingBlockIC;

struct ParityCheckerFixture {
    std::unique_ptr<WorkSpace> workspace;
    IC *ic = nullptr;
    InputSwitch *data[8] = {};
    InputSwitch *cascadeIn = nullptr;
    Led *ledResult = nullptr;
    Simulation *sim = nullptr;

    bool build()
    {
        workspace = std::make_unique<WorkSpace>();
        CircuitBuilder builder(workspace->scene());

        for (auto &sw : data) {
            sw = new InputSwitch();
            builder.add(sw);
        }
        cascadeIn = new InputSwitch();
        ledResult = new Led();
        builder.add(cascadeIn, ledResult);

        ic = loadBuildingBlockIC("level2_parity_checker.panda");
        builder.add(ic);

        for (int i = 0; i < 8; ++i) {
            builder.connect(data[i], 0, ic, QString("Data[%1]").arg(i));
        }
        builder.connect(cascadeIn, 0, ic, "CascadeIn");
        builder.connect(ic, "Parity", ledResult, 0);

        sim = builder.initSimulation();
        sim->update();
        return true;
    }
};

static std::unique_ptr<ParityCheckerFixture> s_level2ParityChecker;

void TestLevel2ParityChecker::initTestCase()
{
    s_level2ParityChecker = std::make_unique<ParityCheckerFixture>();
    QVERIFY(s_level2ParityChecker->build());
}

void TestLevel2ParityChecker::cleanupTestCase()
{
    s_level2ParityChecker.reset();
}

void TestLevel2ParityChecker::cleanup()
{
    if (s_level2ParityChecker && s_level2ParityChecker->sim) {
        s_level2ParityChecker->sim->restart();
        s_level2ParityChecker->sim->update();
    }
}

void TestLevel2ParityChecker::testOddParityChecker()
{
    // 1 when the number of ones, CascadeIn included, is odd
    auto &f = *s_level2ParityChecker;

    for (int value = 0; value < 512; ++value) {
        for (int i = 0; i < 8; ++i) {
            f.data[i]->setOn((value >> i) & 1);
        }
        f.cascadeIn->setOn((value >> 8) & 1);
        f.sim->update();
        QCOMPARE(inputStatus(f.ledResult), qPopulationCount(static_cast<quint32>(value)) % 2 == 1);
    }
}

// 74180 cascade-in XORs a chained parity bit into the check result, so toggling
// CascadeIn flips the output for any fixed input.
void TestLevel2ParityChecker::testCascadeIn()
{
    auto &f = *s_level2ParityChecker;

    // A single 1 → tree parity = 1.
    for (int i = 0; i < 8; ++i) {
        f.data[i]->setOn(i == 4);
    }

    f.cascadeIn->setOn(false);
    f.sim->update();
    QCOMPARE(inputStatus(f.ledResult), true);    // 1 XOR 0 = 1

    f.cascadeIn->setOn(true);
    f.sim->update();
    QCOMPARE(inputStatus(f.ledResult), false);   // 1 XOR 1 = 0
}
