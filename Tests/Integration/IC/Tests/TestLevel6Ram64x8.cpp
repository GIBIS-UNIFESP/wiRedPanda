// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/IC/Tests/TestLevel6Ram64x8.h"

#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Element/GraphicElements/Led.h"
#include "App/Element/IC.h"
#include "Tests/Common/TestUtils.h"
#include "Tests/Integration/IC/Tests/CpuTestUtils.h"

using TestUtils::clockCycle;
using TestUtils::readMultiBitOutput;
using TestUtils::setMultiBitInput;
using CPUTestUtils::loadBuildingBlockIC;

namespace {

constexpr int NUM_WORDS = 64;

struct Ram64x8Fixture {
    std::unique_ptr<WorkSpace> workspace;
    IC *ic = nullptr;
    QVector<InputSwitch *> address;
    QVector<InputSwitch *> dataIn;
    InputSwitch *writeEnable = nullptr;
    InputSwitch *clk = nullptr;
    InputSwitch *reset = nullptr;
    QVector<Led *> dataOut;
    Simulation *sim = nullptr;

    void build()
    {
        workspace = std::make_unique<WorkSpace>();
        CircuitBuilder builder(workspace->scene());

        ic = loadBuildingBlockIC("level6_ram_64x8.panda");
        writeEnable = new InputSwitch();
        clk = new InputSwitch();
        reset = new InputSwitch();
        builder.add(ic, writeEnable, clk, reset);
        builder.connect(writeEnable, 0, ic, "WriteEnable");
        builder.connect(clk, 0, ic, "Clock");
        builder.connect(reset, 0, ic, "Reset");

        for (int i = 0; i < 6; ++i) {
            address.append(new InputSwitch());
            builder.add(address.last());
            builder.connect(address.last(), 0, ic, QString("Address[%1]").arg(i));
        }
        for (int i = 0; i < 8; ++i) {
            dataIn.append(new InputSwitch());
            dataOut.append(new Led());
            builder.add(dataIn.last(), dataOut.last());
            builder.connect(dataIn.last(), 0, ic, QString("DataIn[%1]").arg(i));
            builder.connect(ic, QString("DataOut[%1]").arg(i), dataOut.last(), 0);
        }

        sim = builder.initSimulation();
        sim->update();
    }

    void write(int addr, int value, bool enable = true)
    {
        setMultiBitInput(address, addr);
        setMultiBitInput(dataIn, value);
        writeEnable->setOn(enable);
        sim->update();
        clockCycle(sim, clk);
        writeEnable->setOn(false);
        sim->update();
    }

    int read(int addr)
    {
        setMultiBitInput(address, addr);
        sim->update();
        return readMultiBitOutput(dataOut);
    }
};

std::unique_ptr<Ram64x8Fixture> s_ram;

/// A value that differs for every address and uses all eight data bits.
int patternFor(int addr)
{
    return (addr * 37 + 0x5B) & 0xFF;
}

} // namespace

void TestLevel6RAM64X8::initTestCase()
{
    s_ram = std::make_unique<Ram64x8Fixture>();
    s_ram->build();
}

void TestLevel6RAM64X8::cleanupTestCase()
{
    s_ram.reset();
}

void TestLevel6RAM64X8::cleanup()
{
    s_ram->writeEnable->setOn(false);
    s_ram->reset->setOn(false);
    s_ram->sim->restart();
    s_ram->sim->update();
}

void TestLevel6RAM64X8::testRAMStructure()
{
    // Address[6] + DataIn[8] + WriteEnable + Clock + Reset
    QCOMPARE(s_ram->ic->inputSize(), 17);
    QCOMPARE(s_ram->ic->outputSize(), 8);
}

// Fill the whole memory, then read all of it back: a stuck or swapped address
// line, a dead cell or two words sharing a cell all show up here.
void TestLevel6RAM64X8::testEveryWordIsIndependent()
{
    for (int addr = 0; addr < NUM_WORDS; ++addr) {
        s_ram->write(addr, patternFor(addr));
    }
    for (int addr = 0; addr < NUM_WORDS; ++addr) {
        QCOMPARE(s_ram->read(addr), patternFor(addr));
    }

    // The complement exercises the opposite value of every single cell.
    for (int addr = NUM_WORDS - 1; addr >= 0; --addr) {
        s_ram->write(addr, patternFor(addr) ^ 0xFF);
    }
    for (int addr = 0; addr < NUM_WORDS; ++addr) {
        QCOMPARE(s_ram->read(addr), patternFor(addr) ^ 0xFF);
    }
}

void TestLevel6RAM64X8::testWriteEnableGating()
{
    s_ram->write(0x2A, 0x5A);
    s_ram->write(0x2A, 0xC3, false);
    QCOMPARE(s_ram->read(0x2A), 0x5A);

    // With WriteEnable high, nothing is stored before the clock edge.
    setMultiBitInput(s_ram->dataIn, 0xC3);
    s_ram->writeEnable->setOn(true);
    s_ram->sim->update();
    QCOMPARE(readMultiBitOutput(s_ram->dataOut), 0x5A);
    clockCycle(s_ram->sim, s_ram->clk);
    QCOMPARE(readMultiBitOutput(s_ram->dataOut), 0xC3);
}

void TestLevel6RAM64X8::testReset()
{
    for (int addr = 0; addr < NUM_WORDS; ++addr) {
        s_ram->write(addr, 0xFF);
    }

    // Asynchronous: no clock edge between asserting and releasing it.
    s_ram->reset->setOn(true);
    s_ram->sim->update();
    s_ram->reset->setOn(false);
    s_ram->sim->update();
    for (int addr = 0; addr < NUM_WORDS; ++addr) {
        QCOMPARE(s_ram->read(addr), 0x00);
    }
}
