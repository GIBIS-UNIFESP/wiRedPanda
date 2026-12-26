// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/IC/Tests/TestLevel4Comparator4bit.h"

#include <QFile>

#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Element/GraphicElements/Led.h"
#include "App/Element/IC.h"
#include "Tests/Common/TestUtils.h"
#include "Tests/Integration/IC/Tests/CpuTestUtils.h"

using TestUtils::inputStatus;
using CPUTestUtils::loadBuildingBlockIC;

struct Level4Comparator4bitFixture {
    std::unique_ptr<WorkSpace> workspace;
    IC *ic = nullptr;
    InputSwitch *swA[4] = {}, *swB[4] = {};
    InputSwitch *swGtIn = nullptr, *swEqIn = nullptr, *swLtIn = nullptr;
    Led *ledGreater = nullptr, *ledEqual = nullptr, *ledLess = nullptr;
    Simulation *sim = nullptr;

    bool build()
    {
        workspace = std::make_unique<WorkSpace>();
        CircuitBuilder builder(workspace->scene());

        ic = loadBuildingBlockIC("level4_comparator_4bit.panda");
        builder.add(ic);

        for (int i = 0; i < 4; ++i) {
            swA[i] = new InputSwitch();
            swB[i] = new InputSwitch();
            builder.add(swA[i], swB[i]);
            builder.connect(swA[i], 0, ic, QString("A[%1]").arg(i));
            builder.connect(swB[i], 0, ic, QString("B[%1]").arg(i));
        }
        swGtIn = new InputSwitch();
        swEqIn = new InputSwitch();
        swLtIn = new InputSwitch();
        builder.add(swGtIn, swEqIn, swLtIn);
        builder.connect(swGtIn, 0, ic, "GreaterIn");
        builder.connect(swEqIn, 0, ic, "EqualIn");
        builder.connect(swLtIn, 0, ic, "LessIn");

        ledGreater = new Led();
        ledEqual = new Led();
        ledLess = new Led();
        builder.add(ledGreater, ledEqual, ledLess);

        builder.connect(ic, "Greater", ledGreater, 0);
        builder.connect(ic, "Equal", ledEqual, 0);
        builder.connect(ic, "Less", ledLess, 0);

        sim = builder.initSimulation();
        sim->update();
        return true;
    }

    // 74LS85 standalone tie-off: EqualIn high, GreaterIn/LessIn low.
    void tieStandalone()
    {
        swGtIn->setOn(false);
        swEqIn->setOn(true);
        swLtIn->setOn(false);
    }
};

static std::unique_ptr<Level4Comparator4bitFixture> s_level4Comparator4bit;

void TestLevel4Comparator4Bit::initTestCase()
{
    s_level4Comparator4bit = std::make_unique<Level4Comparator4bitFixture>();
    QVERIFY(s_level4Comparator4bit->build());
}

void TestLevel4Comparator4Bit::cleanupTestCase()
{
    s_level4Comparator4bit.reset();
}

void TestLevel4Comparator4Bit::cleanup()
{
    if (s_level4Comparator4bit && s_level4Comparator4bit->sim) {
        s_level4Comparator4bit->sim->restart();
        s_level4Comparator4bit->sim->update();
    }
}

void TestLevel4Comparator4Bit::testComparator4Bit()
{
    auto &f = *s_level4Comparator4bit;

    f.tieStandalone();
    for (int a = 0; a < 16; ++a) {
        for (int b = 0; b < 16; ++b) {
            for (int i = 0; i < 4; ++i) {
                f.swA[i]->setOn((a >> i) & 1);
                f.swB[i]->setOn((b >> i) & 1);
            }
            f.sim->update();
            QCOMPARE(inputStatus(f.ledGreater), a > b);
            QCOMPARE(inputStatus(f.ledEqual), a == b);
            QCOMPARE(inputStatus(f.ledLess), a < b);
        }
    }
}

// 74LS85 cascade behaviour (same as the level-3 fixture): equal nibbles defer
// to the cascade inputs; unequal nibbles let the local comparison dominate.
void TestLevel4Comparator4Bit::testComparator4BitCascade()
{
    auto &f = *s_level4Comparator4bit;

    auto setAB = [&](int a, int b) {
        for (int i = 0; i < 4; ++i) {
            f.swA[i]->setOn((a >> i) & 1);
            f.swB[i]->setOn((b >> i) & 1);
        }
    };
    auto setCascade = [&](bool gt, bool eq, bool lt) {
        f.swGtIn->setOn(gt);
        f.swEqIn->setOn(eq);
        f.swLtIn->setOn(lt);
    };

    setAB(0xA, 0xA);                    // equal nibbles
    setCascade(true, false, false);
    f.sim->update();
    QVERIFY(inputStatus(f.ledGreater) && !inputStatus(f.ledEqual) && !inputStatus(f.ledLess));

    setCascade(false, true, false);
    f.sim->update();
    QVERIFY(!inputStatus(f.ledGreater) && inputStatus(f.ledEqual) && !inputStatus(f.ledLess));

    setCascade(false, false, true);
    f.sim->update();
    QVERIFY(!inputStatus(f.ledGreater) && !inputStatus(f.ledEqual) && inputStatus(f.ledLess));

    setAB(0xC, 0x3);                    // A > B locally; cascade says less — ignored
    setCascade(false, false, true);
    f.sim->update();
    QVERIFY(inputStatus(f.ledGreater) && !inputStatus(f.ledEqual) && !inputStatus(f.ledLess));

    setAB(0x3, 0xC);                    // A < B locally; cascade says greater — ignored
    setCascade(true, false, false);
    f.sim->update();
    QVERIFY(!inputStatus(f.ledGreater) && !inputStatus(f.ledEqual) && inputStatus(f.ledLess));
}
