// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/IC/Tests/Cpu/TestCPUMemoryInterface.h"

#include "Tests/Integration/IC/Tests/Cpu/CpuHelpers.h"

using TestUtils::clockCycle;
using TestUtils::readMultiBitOutput;

void TestCPUMemoryInterface::initTestCase()
{
    TestUtils::setupTestEnvironment();
}

void TestCPUMemoryInterface::cleanup()
{
}

namespace {

/// The memory circuit and its switches.
struct Memory {
    QVector<InputSwitch *> address, dataIn;
    InputSwitch *memRead = new InputSwitch();
    InputSwitch *memWrite = new InputSwitch();
    InputSwitch *memEnable = new InputSwitch();
    InputSwitch *clock = new InputSwitch();
    QVector<Led *> dataOut;
    std::unique_ptr<WorkSpace> workspace;
    Simulation *sim = nullptr;

    Memory()
    {
        for (int i = 0; i < 8; i++) {
            address.append(new InputSwitch());
            dataIn.append(new InputSwitch());
            dataOut.append(new Led());
        }
        workspace = buildMemoryInterface(address.data(), dataIn.data(), memRead, memWrite, memEnable, clock, dataOut.data());
        sim = workspace->simulation();
    }

    void clockWord(int addr, int data, bool enable, bool write)
    {
        for (int i = 0; i < 8; i++) {
            address[i]->setOn((addr >> i) & 1);
            dataIn[i]->setOn((data >> i) & 1);
        }
        memEnable->setOn(enable);
        memWrite->setOn(write);
        sim->update();
        clockCycle(sim, clock);
        memWrite->setOn(false);
        sim->update();
    }

    int read(int addr, bool enable = true, bool readOn = true)
    {
        for (int i = 0; i < 8; i++) {
            address[i]->setOn((addr >> i) & 1);
        }
        memEnable->setOn(enable);
        memRead->setOn(readOn);
        sim->update();
        const int value = readMultiBitOutput(dataOut);
        memRead->setOn(false);
        sim->update();
        return value;
    }
};

} // namespace

void TestCPUMemoryInterface::testMemoryWriteRead()
{
    // Every word gets its own value first, so a wrong write or read address shows.
    Memory memory;
    const auto value = [](int addr) { return (addr * 37 + 11) & 0xFF; };
    for (int addr = 0; addr < 64; ++addr) {
        memory.clockWord(addr, value(addr), true, true);
    }
    for (int addr = 0; addr < 64; ++addr) {
        QCOMPARE(memory.read(addr), value(addr));
    }
}

void TestCPUMemoryInterface::testMemoryNoWrite()
{
    Memory memory;
    QCOMPARE(memory.read(0x10), 0x00);
    memory.clockWord(0x10, 0xA5, true, true);

    // Neither memWrite nor memEnable alone writes
    memory.clockWord(0x10, 0x5A, true, false);
    QCOMPARE(memory.read(0x10), 0xA5);
    memory.clockWord(0x10, 0x5A, false, true);
    QCOMPARE(memory.read(0x10), 0xA5);

    // Neither memRead nor memEnable alone reads
    QCOMPARE(memory.read(0x10, true, false), 0x00);
    QCOMPARE(memory.read(0x10, false, true), 0x00);
}
