// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/IC/Tests/TestLevel9Cpu16bitRisc.h"

#include <QFile>
#include <QFileInfo>

#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Element/GraphicElements/Led.h"
#include "App/Element/IC.h"
#include "App/Scene/Workspace.h"
#include "Tests/Common/TestUtils.h"
#include "Tests/Integration/IC/Tests/Cpu/Cpu8bitIsa.h"
#include "Tests/Integration/IC/Tests/CpuTestUtils.h"

using TestUtils::readMultiBitOutput;
using TestUtils::setMultiBitInput;
using TestUtils::inputStatus;
using TestUtils::clockCycle;
using CPUTestUtils::loadBuildingBlockIC;

struct Cpu16bitRiscFixture {
    std::unique_ptr<WorkSpace> workspace;
    IC *ic = nullptr;
    InputSwitch *clk = nullptr;
    InputSwitch *reset = nullptr;
    InputSwitch *progAddr[8] = {};
    InputSwitch *progData[16] = {};
    InputSwitch *progWrite = nullptr;
    InputSwitch *regProgAddr[5] = {};
    InputSwitch *regProgData[16] = {};
    InputSwitch *regProgWrite = nullptr;
    QVector<Led *> pcLeds;
    QVector<Led *> resultLeds;
    QVector<Led *> instrLeds;
    QVector<Led *> opcodeLeds;
    Led *zeroLed = nullptr;
    Led *signLed = nullptr;
    Simulation *sim = nullptr;

    bool build()
    {
        workspace = std::make_unique<WorkSpace>();
        CircuitBuilder builder(workspace->scene());

        ic = loadBuildingBlockIC("level9_cpu_16bit_risc.panda");
        builder.add(ic);

        clk = new InputSwitch(); builder.add(clk);
        reset = new InputSwitch(); builder.add(reset);
        progWrite = new InputSwitch(); builder.add(progWrite);
        regProgWrite = new InputSwitch(); builder.add(regProgWrite);
        for (int i = 0; i < 8; i++) {
            progAddr[i] = new InputSwitch(); builder.add(progAddr[i]);
        }
        for (int i = 0; i < 16; i++) {
            progData[i] = new InputSwitch(); builder.add(progData[i]);
        }
        for (int i = 0; i < 5; i++) {
            regProgAddr[i] = new InputSwitch(); builder.add(regProgAddr[i]);
        }
        for (int i = 0; i < 16; i++) {
            regProgData[i] = new InputSwitch(); builder.add(regProgData[i]);
        }

        for (int i = 0; i < 8; i++) {
            auto *p = new Led(); builder.add(p); pcLeds.append(p);
        }
        for (int i = 0; i < 16; i++) {
            auto *r = new Led(); builder.add(r); resultLeds.append(r);
            auto *il = new Led(); builder.add(il); instrLeds.append(il);
        }
        for (int i = 0; i < 5; i++) {
            auto *o = new Led(); builder.add(o); opcodeLeds.append(o);
        }
        zeroLed = new Led(); builder.add(zeroLed);
        signLed = new Led(); builder.add(signLed);

        builder.connect(clk, 0, ic, "Clock");
        builder.connect(reset, 0, ic, "Reset");
        builder.connect(progWrite, 0, ic, "ProgWrite");
        builder.connect(regProgWrite, 0, ic, "RegProgWrite");
        builder.connect(ic, "Zero", zeroLed, 0);
        builder.connect(ic, "Sign", signLed, 0);

        for (int i = 0; i < 8; i++) {
            builder.connect(ic, QString("PC[%1]").arg(i), pcLeds[i], 0);
            builder.connect(progAddr[i], 0, ic, QString("ProgAddr[%1]").arg(i));
        }
        for (int i = 0; i < 16; i++) {
            builder.connect(ic, QString("Result[%1]").arg(i), resultLeds[i], 0);
            builder.connect(ic, QString("Instruction[%1]").arg(i), instrLeds[i], 0);
            builder.connect(progData[i], 0, ic, QString("ProgData[%1]").arg(i));
            builder.connect(regProgData[i], 0, ic, QString("RegProgData[%1]").arg(i));
        }
        for (int i = 0; i < 5; i++) {
            builder.connect(ic, QString("OpCode[%1]").arg(i), opcodeLeds[i], 0);
            builder.connect(regProgAddr[i], 0, ic, QString("RegProgAddr[%1]").arg(i));
        }

        sim = builder.initSimulation();
        sim->update();
        return true;
    }

    int readPC() { return readMultiBitOutput(QVector<GraphicElement *>(pcLeds.begin(), pcLeds.end()), 0); }
    int readResult() { return readMultiBitOutput(QVector<GraphicElement *>(resultLeds.begin(), resultLeds.end()), 0); }
    int readInstr() { return readMultiBitOutput(QVector<GraphicElement *>(instrLeds.begin(), instrLeds.end()), 0); }
    int readOpCode() { return readMultiBitOutput(QVector<GraphicElement *>(opcodeLeds.begin(), opcodeLeds.end()), 0); }

    void resetCpu()
    {
        reset->setOn(true);
        sim->update();
        reset->setOn(false);
        sim->update();
    }

    // Hold Reset while programming, so that the program starts from PC=0 with an empty
    // data memory. The CPU also pauses while a write input is 1 (see
    // testProgrammingPausesCPU), but Reset keeps it still between two writes as well.
    // Call run() to release Reset and start execution.
    void beginProgramming()
    {
        progWrite->setOn(false);
        reset->setOn(true);
        sim->update();
    }

    // Release reset after beginProgramming() and start execution from PC=0.
    void run()
    {
        reset->setOn(false);
        sim->update();
    }

    // Write a 16-bit instruction word at the given program memory address
    void programWord(int address, int word)
    {
        for (int i = 0; i < 8; ++i) {
            progAddr[i]->setOn((address >> i) & 1);
        }
        for (int i = 0; i < 16; ++i) {
            progData[i]->setOn((word >> i) & 1);
        }
        progWrite->setOn(true);
        sim->update();
        clockCycle(sim, clk);
        progWrite->setOn(false);
        sim->update();
    }

    // Write a 16-bit value into the register file at the given index (0..31).
    void programRegister(int regIdx, int value)
    {
        for (int i = 0; i < 5; ++i) {
            regProgAddr[i]->setOn((regIdx >> i) & 1);
        }
        for (int i = 0; i < 16; ++i) {
            regProgData[i]->setOn((value >> i) & 1);
        }
        regProgWrite->setOn(true);
        sim->update();
        clockCycle(sim, clk);
        regProgWrite->setOn(false);
        sim->update();
    }
};

static std::unique_ptr<Cpu16bitRiscFixture> s_level9Cpu16bitRisc;

void TestLevel9CPU16BitRISC::initTestCase()
{
    s_level9Cpu16bitRisc = std::make_unique<Cpu16bitRiscFixture>();
    QVERIFY(s_level9Cpu16bitRisc->build());
}

void TestLevel9CPU16BitRISC::cleanupTestCase()
{
    s_level9Cpu16bitRisc.reset();
}

void TestLevel9CPU16BitRISC::cleanup()
{
    if (s_level9Cpu16bitRisc && s_level9Cpu16bitRisc->sim) {
        s_level9Cpu16bitRisc->sim->restart();
        s_level9Cpu16bitRisc->sim->update();
    }
}

void TestLevel9CPU16BitRISC::testCPUStructure()
{
    auto &f = *s_level9Cpu16bitRisc;
    QVERIFY(f.ic != nullptr);
    // Clock + Reset + ProgAddr[8] + ProgData[16] + ProgWrite
    //   + RegProgAddr[5] + RegProgData[16] + RegProgWrite
    QCOMPARE(f.ic->inputSize(), 49);
    // PC[8] + Instruction[16] + OpCode[5] + Result[16] + Zero + Sign
    QCOMPARE(f.ic->outputSize(), 47);
}

void TestLevel9CPU16BitRISC::testCPUExecution_data()
{
    QTest::addColumn<int>("cycles");
    QTest::addColumn<int>("expectedPC");

    QTest::newRow("initial state") << 0 << 0x00;
    QTest::newRow("after 1 cycle") << 1 << 0x01;
    QTest::newRow("after 2 cycles") << 2 << 0x02;
    QTest::newRow("after 3 cycles") << 3 << 0x03;
    QTest::newRow("after 5 cycles") << 5 << 0x05;
    QTest::newRow("after 10 cycles") << 10 << 0x0A;
}

void TestLevel9CPU16BitRISC::testCPUExecution()
{
    QFETCH(int, cycles);
    QFETCH(int, expectedPC);

    auto &f = *s_level9Cpu16bitRisc;

    f.resetCpu();

    for (int i = 0; i < cycles; i++) {
        clockCycle(f.sim, f.clk);
    }

    QCOMPARE(f.readPC(), expectedPC);
}

void TestLevel9CPU16BitRISC::testCPUReset()
{
    auto &f = *s_level9Cpu16bitRisc;

    f.resetCpu();

    for (int i = 0; i < 5; i++) {
        clockCycle(f.sim, f.clk);
    }
    QCOMPARE(f.readPC(), 5);

    f.resetCpu();
    QCOMPARE(f.readPC(), 0);
}

// Programming several words with Reset held leaves the program counter at 0.
void TestLevel9CPU16BitRISC::testPCDoesNotDriftDuringProgramming()
{
    auto &f = *s_level9Cpu16bitRisc;

    f.beginProgramming();
    for (int addr = 0; addr < 4; ++addr) {
        f.programWord(addr, ((addr + 1) << 11) | (addr << 6) | addr);
    }
    f.run();

    QCOMPARE(f.readPC(), 0);
}

// Without Reset, programming pauses the CPU instead of running: the clock edges
// that write a register or an instruction must not run the instruction at PC.
void TestLevel9CPU16BitRISC::testProgrammingPausesCPU()
{
    auto &f = *s_level9Cpu16bitRisc;

    f.beginProgramming();
    f.programRegister(3, 0x1000);
    f.programWord(0, (ADD << 11) | (3 << 6) | 0x01);
    f.programWord(1, (ADD << 11) | (3 << 6) | 0x01);
    f.programWord(2, (SHL << 11) | (3 << 6));
    f.run();
    clockCycle(f.sim, f.clk);
    QCOMPARE(f.readPC(), 1);   // R3 = 0x1001

    // Replace the next instruction, and write another register
    f.programWord(1, (OR << 11) | (3 << 6) | 0x30);
    f.programRegister(4, 0x5555);
    QCOMPARE(f.readPC(), 1);
    QCOMPARE(f.readInstr(), (OR << 11) | (3 << 6) | 0x30);
    QCOMPARE(f.readResult(), 0x1031);

    // It goes on from there
    clockCycle(f.sim, f.clk);
    QCOMPARE(f.readPC(), 2);
    QCOMPARE(f.readResult(), 0x2062);
}

void TestLevel9CPU16BitRISC::testInstrWordVisible()
{
    auto &f = *s_level9Cpu16bitRisc;

    // A distinctive, byte-asymmetric instruction word (low byte 0x34, high 0x12)
    // must show up on Instruction while PC still points at it.
    f.beginProgramming();
    f.programWord(0x00, 0x1234);
    f.programWord(0x01, 0xEDCB);
    f.run();

    QCOMPARE(f.readPC(), 0);
    QCOMPARE(f.readInstr(), 0x1234);
    clockCycle(f.sim, f.clk);
    QCOMPARE(f.readPC(), 1);
    QCOMPARE(f.readInstr(), 0xEDCB);
}

void TestLevel9CPU16BitRISC::testOpCodeInValidRange()
{
    auto &f = *s_level9Cpu16bitRisc;

    // Program a real instruction whose OpCode field is the maximum 5-bit value
    // and confirm the decoded OpCode output matches it.
    constexpr int OPCODE = 0x1F;
    f.beginProgramming();
    f.programWord(0x00, (OPCODE << 11) | (0x0A << 6) | 0x15);
    f.run();

    QCOMPARE(f.readOpCode(), OPCODE);
}

void TestLevel9CPU16BitRISC::testResultRegisterReadable()
{
    auto &f = *s_level9Cpu16bitRisc;

    // Program a real SUB instruction and confirm the ALU result output:
    // SUB R5, 0x20 computes Reg[5] - 0x20.
    f.beginProgramming();
    f.programRegister(5, 0x1234);
    f.programWord(0x00, (1 << 11) | (0x05 << 6) | 0x20);
    f.run();

    // Single-cycle decode is combinational from RawInstr — valid without a clock.
    QCOMPARE(f.readResult(), 0x1214);
}

void TestLevel9CPU16BitRISC::testInstrOpCodeFieldConsistency()
{
    auto &f = *s_level9Cpu16bitRisc;

    f.beginProgramming();

    // Program distinct opcodes so the consistency check is not vacuous
    for (int addr = 0; addr < 5; ++addr) {
        f.programWord(addr, ((addr + 3) << 11) | (addr << 6) | addr);
    }
    f.run();

    for (int addr = 0; addr < 5; ++addr) {
        QCOMPARE(f.readInstr(), ((addr + 3) << 11) | (addr << 6) | addr);
        QCOMPARE(f.readOpCode(), addr + 3);
        clockCycle(f.sim, f.clk);
    }
}

// OpCode[4:3] selects the instruction class: 00 and 01 = ALU, 10 = Load,
// 11 = Store.
static int encodeMemInstr(bool isStore, int destReg, int srcBits)
{
    const int opClass = isStore ? 0x18 : 0x10;
    return (opClass << 11) | (destReg << 6) | srcBits;
}

// Rd = Rd op imm for every ALU operation: the live Result must be right, and the
// same value must land in Rd (read back by the next instruction, ADD Rd, 0).
// Word layout: [15:11]=OpCode, [10:6]=DestReg, [5:0]=SrcBits (immediate).
void TestLevel9CPU16BitRISC::testCPUComputesOnDecodedFields_data()
{
    QTest::addColumn<int>("opcode");
    QTest::addColumn<int>("rd");
    QTest::addColumn<int>("imm");
    QTest::addColumn<int>("expected");

    QTest::newRow("ADD") << 0 << 0x1234 << 0x15 << 0x1249;
    QTest::newRow("ADD carries across the byte boundary") << 0 << 0x00FF << 0x01 << 0x0100;
    QTest::newRow("ADD wraps") << 0 << 0xFFFF << 0x01 << 0x0000;
    QTest::newRow("SUB is Rd - imm") << 1 << 9 << 5 << 4;
    QTest::newRow("SUB borrows across the byte boundary") << 1 << 0x0100 << 0x01 << 0x00FF;
    QTest::newRow("SUB below zero") << 1 << 5 << 9 << 0xFFFC;
    QTest::newRow("AND") << 2 << 0xABCD << 0x2A << 0x0008;
    QTest::newRow("OR") << 3 << 0xAB00 << 0x15 << 0xAB15;
    QTest::newRow("XOR") << 4 << 0xABFF << 0x3F << 0xABC0;
    QTest::newRow("NOT acts on Rd") << 5 << 0x1234 << 0x3F << 0xEDCB;
    QTest::newRow("SHL acts on Rd") << 6 << 0x4081 << 0x3F << 0x8102;
    QTest::newRow("SHL drops bit 15") << 6 << 0x8000 << 0x3F << 0x0000;
    QTest::newRow("SHR acts on Rd") << 7 << 0x8102 << 0x3F << 0x4081;
    QTest::newRow("SHR drops bit 0") << 7 << 0x0001 << 0x3F << 0x0000;
    QTest::newRow("class 01 is ALU too: SUB") << 0x09 << 9 << 5 << 4;
}

void TestLevel9CPU16BitRISC::testCPUComputesOnDecodedFields()
{
    QFETCH(int, opcode);
    QFETCH(int, rd);
    QFETCH(int, imm);
    QFETCH(int, expected);

    auto &f = *s_level9Cpu16bitRisc;

    constexpr int destReg = 1;

    f.beginProgramming();
    f.programRegister(destReg, rd);
    f.programWord(0x00, (opcode << 11) | (destReg << 6) | imm);
    f.programWord(0x01, destReg << 6);   // ADD Rd, 0
    f.run();

    QCOMPARE(f.readResult(), expected);  // live, before any clock edge
    QCOMPARE(inputStatus(f.zeroLed), expected == 0);
    QCOMPARE(inputStatus(f.signLed), expected >= 0x8000);
    clockCycle(f.sim, f.clk);
    QCOMPARE(f.readResult(), expected);  // read back from Rd
}

// All 32 registers: give each one its own value through an executed instruction,
// then read them all back. Fails if any DestReg bit is stuck, or if a write
// touches another register.
void TestLevel9CPU16BitRISC::testEveryRegister()
{
    auto &f = *s_level9Cpu16bitRisc;

    f.beginProgramming();
    for (int reg = 0; reg < 32; ++reg) {
        f.programRegister(reg, 0x0100 * reg);
        f.programWord(reg, (reg << 6) | (63 - reg));   // ADD Rreg, 63 - reg
        f.programWord(32 + reg, reg << 6);             // ADD Rreg, 0
    }
    f.run();

    for (int i = 0; i < 64; ++i) {
        const int reg = i % 32;
        QCOMPARE(f.readResult(), 0x0100 * reg + 63 - reg);
        clockCycle(f.sim, f.clk);
    }
}

// Load and Store reach all 64 words the 6-bit address field can name.
void TestLevel9CPU16BitRISC::testEveryDataWord()
{
    auto &f = *s_level9Cpu16bitRisc;

    // Two passes over the memory in blocks of 32: the data memory is cleared by
    // Reset, so a block's stores and loads have to be one program.
    for (int block = 0; block < 2; ++block) {
        f.beginProgramming();
        for (int i = 0; i < 32; ++i) {
            const int addr = block * 32 + i;
            f.programRegister(i, 0xA500 + addr * 3);
            f.programWord(i, encodeMemInstr(true, i, addr));
            f.programWord(32 + i, encodeMemInstr(false, 31 - i, addr));
        }
        f.run();

        for (int i = 0; i < 32; ++i) {
            clockCycle(f.sim, f.clk);
        }
        for (int i = 0; i < 32; ++i) {
            QCOMPARE(f.readResult(), 0xA500 + (block * 32 + i) * 3);
            clockCycle(f.sim, f.clk);
        }
    }
}

void TestLevel9CPU16BitRISC::testISA_Store()
{
    auto &f = *s_level9Cpu16bitRisc;

    f.beginProgramming();
    f.programRegister(3, 0xABCD);
    // Store Reg[3] to mem[5] at addr 0,
    // then a Load from the same address at addr 1.
    f.programWord(0x00, encodeMemInstr(true, 3, 5));
    f.programWord(0x01, encodeMemInstr(false, 4, 5));  // Load mem[5] -> Reg[4]
    f.run();

    // Store's MemRead=0, so Result live-shows the ALU passthrough, not the
    // stored value — only a subsequent Load can observe what was written.
    clockCycle(f.sim, f.clk);  // execute the Store (mem[5]=0xABCD), advance PC to 1

    // PC=1: the Load instruction is now live; its combinational read of
    // mem[5] reflects the value the Store just committed on the prior edge.
    QCOMPARE(f.readResult(), 0xABCD);
}

void TestLevel9CPU16BitRISC::testISA_Load()
{
    auto &f = *s_level9Cpu16bitRisc;

    // Data memory starts at all zeros; Load from any address should give 0.
    f.beginProgramming();
    f.programWord(0x00, encodeMemInstr(false, 1, 2));
    f.run();

    QCOMPARE(f.readResult(), 0x0000);
}

// Load must write Reg[DestReg], not only the Result output.
void TestLevel9CPU16BitRISC::testLoadWritesBackToRegister()
{
    auto &f = *s_level9Cpu16bitRisc;

    f.beginProgramming();
    f.programRegister(6, 0x1357);
    f.programWord(0x00, encodeMemInstr(true, 6, 1));   // mem[1] = Reg[6] = 0x1357
    f.programWord(0x01, encodeMemInstr(false, 7, 1));  // Reg[7] = mem[1]
    // ADD R7, 0: its live Result equals whatever Reg[7] holds.
    f.programWord(0x02, (0 << 11) | (7 << 6) | 0);
    f.run();

    clockCycle(f.sim, f.clk);  // PC 0->1: execute the Store (mem[1] = 0x1357)
    clockCycle(f.sim, f.clk);  // PC 1->2: execute the Load (Reg[7] <= mem[1]); ADD now live

    QCOMPARE(f.readResult(), 0x1357);
}

void TestLevel9CPU16BitRISC::testStoreDoesNotWriteBackToRegister()
{
    auto &f = *s_level9Cpu16bitRisc;

    f.beginProgramming();
    f.programRegister(2, 0x2222);
    f.programWord(0x00, encodeMemInstr(true, 2, 3));  // Store Reg[2] to mem[3]
    // ADD R2, 0 reads Reg[2] back; if Store had clobbered it, this would no
    // longer read 0x2222.
    f.programWord(0x01, (0 << 11) | (2 << 6) | 0);
    f.run();

    clockCycle(f.sim, f.clk);  // advance PC to 1, execute the Store

    QCOMPARE(f.readResult(), 0x2222);
}
