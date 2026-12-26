// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/IC/Tests/TestLevel2ParityGenerator.h"

#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Element/GraphicElements/Led.h"
#include "App/Element/GraphicElements/Xor.h"
#include "App/Element/IC.h"
#include "Tests/Common/TestUtils.h"
#include "Tests/Integration/IC/Tests/CpuTestUtils.h"

using TestUtils::inputStatus;
using TestUtils::setMultiBitInput;
using CPUTestUtils::loadBuildingBlockIC;

struct ParityGeneratorFixture {
    std::unique_ptr<WorkSpace> workspace;
    IC *ic = nullptr;
    InputSwitch *dataInputs[4] = {};
    InputSwitch *cascadeIn = nullptr;
    Led *cascadeOutput = nullptr;
    Led *parityOutput = nullptr;
    Simulation *sim = nullptr;

    bool build()
    {
        workspace = std::make_unique<WorkSpace>();
        CircuitBuilder builder(workspace->scene());

        for (int i = 0; i < 4; ++i) {
            dataInputs[i] = new InputSwitch();
            builder.add(dataInputs[i]);
        }
        cascadeIn = new InputSwitch();
        builder.add(cascadeIn);
        parityOutput = new Led();
        cascadeOutput = new Led();
        builder.add(parityOutput, cascadeOutput);

        ic = loadBuildingBlockIC("level2_parity_generator.panda");
        builder.add(ic);

        for (int i = 0; i < 4; ++i) {
            builder.connect(dataInputs[i], 0, ic, QString("Data[%1]").arg(i));
        }
        builder.connect(cascadeIn, 0, ic, "CascadeIn");
        builder.connect(ic, "Parity", parityOutput, 0);
        builder.connect(ic, "CascadeOut", cascadeOutput, 0);

        sim = builder.initSimulation();
        sim->update();
        return true;
    }
};

static std::unique_ptr<ParityGeneratorFixture> s_level2ParityGenerator;

void TestLevel2ParityGenerator::initTestCase()
{
    s_level2ParityGenerator = std::make_unique<ParityGeneratorFixture>();
    QVERIFY(s_level2ParityGenerator->build());
}

void TestLevel2ParityGenerator::cleanupTestCase()
{
    s_level2ParityGenerator.reset();
}

void TestLevel2ParityGenerator::cleanup()
{
    if (s_level2ParityGenerator && s_level2ParityGenerator->sim) {
        s_level2ParityGenerator->sim->restart();
        s_level2ParityGenerator->sim->update();
    }
}

// ============================================================
// Parity Generator Tests
// ============================================================

void TestLevel2ParityGenerator::testParityGenerator_data()
{
    QTest::addColumn<int>("dataValue");
    QTest::addColumn<bool>("expectedParity");

    // Test all 16 possible 4-bit values
    // Odd parity: the parity bit makes the total number of 1s (data + parity) odd

    QTest::newRow("0000 (0 ones) → parity 1") << 0x0 << true;      // Even number of 1s
    QTest::newRow("0001 (1 ones) → parity 0") << 0x1 << false;       // Odd number of 1s
    QTest::newRow("0010 (1 ones) → parity 0") << 0x2 << false;       // Odd number of 1s
    QTest::newRow("0011 (2 ones) → parity 1") << 0x3 << true;      // Even number of 1s
    QTest::newRow("0100 (1 ones) → parity 0") << 0x4 << false;       // Odd number of 1s
    QTest::newRow("0101 (2 ones) → parity 1") << 0x5 << true;      // Even number of 1s
    QTest::newRow("0110 (2 ones) → parity 1") << 0x6 << true;      // Even number of 1s
    QTest::newRow("0111 (3 ones) → parity 0") << 0x7 << false;       // Odd number of 1s
    QTest::newRow("1000 (1 ones) → parity 0") << 0x8 << false;       // Odd number of 1s
    QTest::newRow("1001 (2 ones) → parity 1") << 0x9 << true;      // Even number of 1s
    QTest::newRow("1010 (2 ones) → parity 1") << 0xA << true;      // Even number of 1s
    QTest::newRow("1011 (3 ones) → parity 0") << 0xB << false;       // Odd number of 1s
    QTest::newRow("1100 (2 ones) → parity 1") << 0xC << true;      // Even number of 1s
    QTest::newRow("1101 (3 ones) → parity 0") << 0xD << false;       // Odd number of 1s
    QTest::newRow("1110 (3 ones) → parity 0") << 0xE << false;       // Odd number of 1s
    QTest::newRow("1111 (4 ones) → parity 1") << 0xF << true;      // Even number of 1s
}

void TestLevel2ParityGenerator::testParityGenerator()
{
    QFETCH(int, dataValue);
    QFETCH(bool, expectedParity);

    auto &f = *s_level2ParityGenerator;

    for (int i = 0; i < 4; ++i) {
        f.dataInputs[i]->setOn((dataValue >> i) & 1);
    }
    f.sim->update();

    QCOMPARE(inputStatus(f.parityOutput), expectedParity);
    QCOMPARE(inputStatus(f.cascadeOutput), !expectedParity);
}

// CascadeIn is XORed into the running parity, so toggling it flips both outputs.
void TestLevel2ParityGenerator::testCascadeIn()
{
    auto &f = *s_level2ParityGenerator;

    // Fixed data 0x1: one 1-bit, so the odd-parity bit is 0.
    for (int i = 0; i < 4; ++i) {
        f.dataInputs[i]->setOn(i == 0);
    }

    f.cascadeIn->setOn(false);
    f.sim->update();
    QCOMPARE(inputStatus(f.parityOutput), false);
    QCOMPARE(inputStatus(f.cascadeOutput), true);

    f.cascadeIn->setOn(true);
    f.sim->update();
    QCOMPARE(inputStatus(f.parityOutput), true);
    QCOMPARE(inputStatus(f.cascadeOutput), false);
}

// Two generators chained through CascadeOut cover 8 data bits, and two chained
// checkers must accept what they emit and reject any single flipped bit.
void TestLevel2ParityGenerator::testGeneratorFeedsChecker()
{
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());

    IC *low = loadBuildingBlockIC("level2_parity_generator.panda");
    IC *high = loadBuildingBlockIC("level2_parity_generator.panda");
    IC *checkLow = loadBuildingBlockIC("level2_parity_checker.panda");
    IC *checkHigh = loadBuildingBlockIC("level2_parity_checker.panda");
    auto *valid = new Led();
    auto *flipBit = new InputSwitch();
    auto *received = new Xor();
    builder.add(low, high, checkLow, checkHigh, valid, flipBit, received);

    QVector<InputSwitch *> data;
    for (int i = 0; i < 8; ++i) {
        auto *bit = new InputSwitch();
        data.append(bit);
        builder.add(bit);
        builder.connect(bit, 0, (i < 4) ? low : high, QString("Data[%1]").arg(i % 4));
        // Data bit 0 reaches the checker through an XOR that can corrupt it.
        if (i == 0) {
            builder.connect(bit, 0, received, 0);
            builder.connect(flipBit, 0, received, 1);
            builder.connect(received, 0, checkLow, "Data[0]");
        } else {
            builder.connect(bit, 0, (i < 4) ? checkLow : checkHigh, QString("Data[%1]").arg(i % 4));
        }
    }
    builder.connect(low, "CascadeOut", high, "CascadeIn");
    builder.connect(high, "Parity", checkHigh, "Data[4]");
    builder.connect(checkLow, "Parity", checkHigh, "CascadeIn");
    builder.connect(checkHigh, "Parity", valid, 0);

    auto *sim = builder.initSimulation();
    for (int value = 0; value < 256; ++value) {
        setMultiBitInput(data, value);
        flipBit->setOn(false);
        sim->update();
        QVERIFY2(inputStatus(valid), qPrintable(QString("0x%1 rejected").arg(value, 2, 16, QChar('0'))));
        flipBit->setOn(true);
        sim->update();
        QVERIFY2(!inputStatus(valid), qPrintable(QString("0x%1: corrupted bit accepted").arg(value, 2, 16, QChar('0'))));
    }
}
