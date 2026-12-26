// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/IC/Tests/TestLevel8DecodeStage.h"

#include <QFile>
#include <QFileInfo>

#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Element/GraphicElements/Led.h"
#include "App/Element/IC.h"
#include "App/Scene/Workspace.h"
#include "Tests/Common/TestUtils.h"
#include "Tests/Integration/IC/Tests/CpuTestUtils.h"

using TestUtils::readMultiBitOutput;
using TestUtils::setMultiBitInput;
using TestUtils::inputStatus;
using CPUTestUtils::loadBuildingBlockIC;

struct DecodeStageFixture {
    std::unique_ptr<WorkSpace> workspace;
    IC *ic = nullptr;
    QVector<InputSwitch *> opcodeInputs;
    QVector<Led *> aluopLeds;
    QVector<Led *> decodedLineLeds;
    Led *regwriteLed = nullptr;
    Led *memreadLed = nullptr;
    Led *memwriteLed = nullptr;
    Simulation *sim = nullptr;

    bool build()
    {
        workspace = std::make_unique<WorkSpace>();
        CircuitBuilder builder(workspace->scene());

        ic = loadBuildingBlockIC("level8_decode_stage.panda");
        builder.add(ic);

        for (int i = 0; i < 5; i++) {
            auto *sw = new InputSwitch(); builder.add(sw); opcodeInputs.append(sw);
        }
        for (int i = 0; i < 3; i++) {
            auto *led = new Led(); builder.add(led); aluopLeds.append(led);
        }
        regwriteLed = new Led(); builder.add(regwriteLed);
        memreadLed = new Led(); builder.add(memreadLed);
        memwriteLed = new Led(); builder.add(memwriteLed);

        for (int i = 0; i < 5; i++) {
            builder.connect(opcodeInputs[i], 0, ic, QString("OpCode[%1]").arg(i));
        }
        for (int i = 0; i < 3; i++) {
            builder.connect(ic, QString("ALUOp[%1]").arg(i), aluopLeds[i], 0);
        }
        builder.connect(ic, "RegWrite", regwriteLed, 0);
        builder.connect(ic, "MemRead", memreadLed, 0);
        builder.connect(ic, "MemWrite", memwriteLed, 0);
        for (int i = 0; i < 32; i++) {
            auto *led = new Led(); builder.add(led); decodedLineLeds.append(led);
            builder.connect(ic, QString("Op[%1]").arg(i), decodedLineLeds[i], 0);
        }

        sim = builder.initSimulation();
        sim->update();
        return true;
    }

    int readALUOp()
    {
        return readMultiBitOutput(QVector<GraphicElement *>(aluopLeds.begin(), aluopLeds.end()), 0);
    }
};

static std::unique_ptr<DecodeStageFixture> s_level8DecodeStage;

void TestLevel8DecodeStage::initTestCase()
{
    s_level8DecodeStage = std::make_unique<DecodeStageFixture>();
    QVERIFY(s_level8DecodeStage->build());
}

void TestLevel8DecodeStage::cleanupTestCase()
{
    s_level8DecodeStage.reset();
}

void TestLevel8DecodeStage::cleanup()
{
    if (s_level8DecodeStage && s_level8DecodeStage->sim) {
        s_level8DecodeStage->sim->restart();
        s_level8DecodeStage->sim->update();
    }
}

void TestLevel8DecodeStage::testDecodeStage_data()
{
    QTest::addColumn<int>("opcode");
    QTest::addColumn<int>("expectedALUOp");
    QTest::addColumn<bool>("expectedRegWrite");
    QTest::addColumn<bool>("expectedMemRead");
    QTest::addColumn<bool>("expectedMemWrite");

    // All 32 opcodes. OpCode[4:3] is the class, OpCode[2:0] the ALU operation;
    // everything except Store writes a register.
    for (int opcode = 0; opcode < 32; ++opcode) {
        const int opClass = opcode >> 3;
        const bool load = (opClass == 0b10);
        const bool store = (opClass == 0b11);
        const char *name = load ? "Load" : (store ? "Store" : "ALU");
        QTest::addRow("%s 0x%02X", name, opcode) << opcode << (opcode & 7) << !store << load << store;
    }
}

void TestLevel8DecodeStage::testDecodeStage()
{
    QFETCH(int, opcode);
    QFETCH(int, expectedALUOp);
    QFETCH(bool, expectedRegWrite);
    QFETCH(bool, expectedMemRead);
    QFETCH(bool, expectedMemWrite);

    auto &f = *s_level8DecodeStage;

    setMultiBitInput(f.opcodeInputs, opcode);
    f.sim->update();

    QCOMPARE(f.readALUOp(), expectedALUOp);
    QCOMPARE(inputStatus(f.regwriteLed), expectedRegWrite);
    QCOMPARE(inputStatus(f.memreadLed), expectedMemRead);
    QCOMPARE(inputStatus(f.memwriteLed), expectedMemWrite);
}

void TestLevel8DecodeStage::testDecodeStageStructure()
{
    auto &f = *s_level8DecodeStage;

    QVERIFY(f.ic != nullptr);
    // OpCode[5] only: the stage is purely combinational
    QCOMPARE(f.ic->inputSize(), 5);
    // ALUOp[3] + RegWrite + MemRead + MemWrite + Op[32]
    QCOMPARE(f.ic->outputSize(), 38);
}

// Exactly one Op line fires per opcode, and it is line number == opcode
// (one-hot decode)
void TestLevel8DecodeStage::testInstrDecodedLinesOneHot()
{
    auto &f = *s_level8DecodeStage;

    for (int opcode = 0; opcode < 32; ++opcode) {
        setMultiBitInput(f.opcodeInputs, opcode);
        f.sim->update();

        for (int line = 0; line < 32; ++line) {
            QVERIFY2(inputStatus(f.decodedLineLeds[line]) == (line == opcode),
                qPrintable(QString("opcode %1: line %2 should be %3")
                    .arg(opcode).arg(line).arg(line == opcode ? "active" : "inactive")));
        }
    }
}
