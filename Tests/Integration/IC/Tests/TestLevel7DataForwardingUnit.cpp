// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Integration/IC/Tests/TestLevel7DataForwardingUnit.h"

#include <QFile>
#include <QFileInfo>

#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Element/GraphicElements/Led.h"
#include "App/Element/IC.h"
#include "App/Scene/Workspace.h"
#include "Tests/Common/TestUtils.h"
#include "Tests/Integration/IC/Tests/CpuTestUtils.h"

using TestUtils::setMultiBitInput;
using TestUtils::readMultiBitOutput;
using CPUTestUtils::loadBuildingBlockIC;

namespace {

struct DataForwardingUnitFixture {
    std::unique_ptr<WorkSpace> workspace;
    IC *ic = nullptr;
    QVector<InputSwitch *> sourceReg, registerData;
    QVector<InputSwitch *> exReg, exRegWrite, exData;
    QVector<InputSwitch *> memReg, memRegWrite, memData;
    QVector<Led *> forwardedData;
    Simulation *sim = nullptr;

    void build()
    {
        workspace = std::make_unique<WorkSpace>();
        CircuitBuilder builder(workspace->scene());

        ic = loadBuildingBlockIC("level7_data_forwarding_unit.panda");
        builder.add(ic);

        const auto addBus = [&](QVector<InputSwitch *> &bus, const QString &name, int width) {
            for (int i = 0; i < width; ++i) {
                bus.append(new InputSwitch());
                builder.add(bus.last());
                builder.connect(bus.last(), 0, ic, (width == 1) ? name : QString("%1[%2]").arg(name).arg(i));
            }
        };
        addBus(sourceReg, "SourceReg", 3);
        addBus(registerData, "RegisterData", 8);
        addBus(exReg, "ExReg", 3);
        addBus(exRegWrite, "ExRegWrite", 1);
        addBus(exData, "ExData", 8);
        addBus(memReg, "MemReg", 3);
        addBus(memRegWrite, "MemRegWrite", 1);
        addBus(memData, "MemData", 8);
        for (int i = 0; i < 8; ++i) {
            forwardedData.append(new Led());
            builder.add(forwardedData.last());
            builder.connect(ic, QString("ForwardedData[%1]").arg(i), forwardedData.last(), 0);
        }

        sim = builder.initSimulation();
        sim->update();
    }

    void setData(int registerValue, int exValue, int memValue)
    {
        setMultiBitInput(registerData, registerValue);
        setMultiBitInput(exData, exValue);
        setMultiBitInput(memData, memValue);
    }
};

std::unique_ptr<DataForwardingUnitFixture> s_unit;

} // namespace

void TestLevel7DataForwardingUnit::initTestCase()
{
    s_unit = std::make_unique<DataForwardingUnitFixture>();
    s_unit->build();
}

void TestLevel7DataForwardingUnit::cleanupTestCase()
{
    s_unit.reset();
}

// Every combination of the three register numbers and the two write enables. The
// three data values differ in every bit pair, so the wrong source always shows.
void TestLevel7DataForwardingUnit::testHazardDetection()
{
    auto &f = *s_unit;

    constexpr int registerValue = 0x0F;
    constexpr int exValue = 0x33;
    constexpr int memValue = 0x55;
    f.setData(registerValue, exValue, memValue);

    for (int source = 0; source < 8; ++source) {
        setMultiBitInput(f.sourceReg, source);
        for (int ex = 0; ex < 8; ++ex) {
            setMultiBitInput(f.exReg, ex);
            for (int mem = 0; mem < 8; ++mem) {
                setMultiBitInput(f.memReg, mem);
                for (int writes = 0; writes < 4; ++writes) {
                    const bool exWrites = writes & 1;
                    const bool memWrites = writes & 2;
                    f.exRegWrite[0]->setOn(exWrites);
                    f.memRegWrite[0]->setOn(memWrites);
                    f.sim->update();

                    // The instruction one stage ahead is the more recent writer.
                    const int expected = (exWrites && ex == source)     ? exValue
                                         : (memWrites && mem == source) ? memValue
                                                                        : registerValue;
                    QCOMPARE(readMultiBitOutput(f.forwardedData), expected);
                }
            }
        }
    }
}

// Each data bit must travel on its own lane, from each of the three sources.
void TestLevel7DataForwardingUnit::testDataLanes()
{
    auto &f = *s_unit;

    setMultiBitInput(f.sourceReg, 5);
    setMultiBitInput(f.exReg, 5);
    setMultiBitInput(f.memReg, 5);
    for (int selected = 0; selected < 3; ++selected) {
        f.exRegWrite[0]->setOn(selected == 1);
        f.memRegWrite[0]->setOn(selected == 2);
        for (int bit = 0; bit < 8; ++bit) {
            for (const int value : {1 << bit, 0xFF ^ (1 << bit)}) {
                const int other = value ^ 0xFF;
                f.setData(selected == 0 ? value : other, selected == 1 ? value : other, selected == 2 ? value : other);
                f.sim->update();
                QCOMPARE(readMultiBitOutput(f.forwardedData), value);
            }
        }
    }
}

void TestLevel7DataForwardingUnit::testDataForwardingUnitStructure()
{
    // SourceReg[3] + 3 x data[8] + 2 x (register number[3] + write enable)
    QCOMPARE(s_unit->ic->inputSize(), 35);
    QCOMPARE(s_unit->ic->outputSize(), 8);
}
