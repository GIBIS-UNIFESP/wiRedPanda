// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Presentation/ElementPresenter.h"
#include "Tests/Runners/RunnerUtils.h"

// integration/ic/tests/cpu
#include "Tests/Integration/IC/Tests/Cpu/TestCPUAlu.h"
#include "Tests/Integration/IC/Tests/Cpu/TestCPUBranch.h"
#include "Tests/Integration/IC/Tests/Cpu/TestCPUControlUnit.h"
#include "Tests/Integration/IC/Tests/Cpu/TestCPUDecoders.h"
#include "Tests/Integration/IC/Tests/Cpu/TestCPUInstructionExecute.h"
#include "Tests/Integration/IC/Tests/Cpu/TestCPUInstructionFetch.h"
#include "Tests/Integration/IC/Tests/Cpu/TestCPUIntegration.h"
#include "Tests/Integration/IC/Tests/Cpu/TestCPUMemoryInterface.h"
#include "Tests/Integration/IC/Tests/Cpu/TestCPUProgramCounter.h"
#include "Tests/Integration/IC/Tests/Cpu/TestCPURegisterBank.h"
#include "Tests/Integration/IC/Tests/Cpu/TestCPURegisters.h"
// integration/ic/tests
#include "Tests/Integration/IC/Tests/TestICFixtureLayout.h"
#include "Tests/Integration/IC/Tests/TestLevel1DFlipFlop.h"
#include "Tests/Integration/IC/Tests/TestLevel1DLatch.h"
#include "Tests/Integration/IC/Tests/TestLevel1JkFlipFlop.h"
#include "Tests/Integration/IC/Tests/TestLevel1SrLatch.h"
#include "Tests/Integration/IC/Tests/TestLevel2Decoder2to4.h"
#include "Tests/Integration/IC/Tests/TestLevel2Decoder3to8.h"
#include "Tests/Integration/IC/Tests/TestLevel2Decoder4to16.h"
#include "Tests/Integration/IC/Tests/TestLevel2Decoder5to32.h"
#include "Tests/Integration/IC/Tests/TestLevel2FullAdder1bit.h"
#include "Tests/Integration/IC/Tests/TestLevel2HalfAdder.h"
#include "Tests/Integration/IC/Tests/TestLevel2Mux2to1.h"
#include "Tests/Integration/IC/Tests/TestLevel2Mux4to1.h"
#include "Tests/Integration/IC/Tests/TestLevel2Mux8to1.h"
#include "Tests/Integration/IC/Tests/TestLevel2ParityChecker.h"
#include "Tests/Integration/IC/Tests/TestLevel2ParityGenerator.h"
#include "Tests/Integration/IC/Tests/TestLevel2PriorityEncoder8to3.h"
#include "Tests/Integration/IC/Tests/TestLevel2PriorityMux3to1.h"
#include "Tests/Integration/IC/Tests/TestLevel3AluSelector5way.h"
#include "Tests/Integration/IC/Tests/TestLevel3Bcd7segmentDecoder.h"
#include "Tests/Integration/IC/Tests/TestLevel3Comparator4bit.h"
#include "Tests/Integration/IC/Tests/TestLevel3Comparator4bitEquality.h"
#include "Tests/Integration/IC/Tests/TestLevel3Register1bit.h"
#include "Tests/Integration/IC/Tests/TestLevel4BinaryCounter4bit.h"
#include "Tests/Integration/IC/Tests/TestLevel4BusMux4bit.h"
#include "Tests/Integration/IC/Tests/TestLevel4BusMux8bit.h"
#include "Tests/Integration/IC/Tests/TestLevel4Comparator4bit.h"
#include "Tests/Integration/IC/Tests/TestLevel4JohnsonCounter4bit.h"
#include "Tests/Integration/IC/Tests/TestLevel4Ram4x1.h"
#include "Tests/Integration/IC/Tests/TestLevel4Ram8x1.h"
#include "Tests/Integration/IC/Tests/TestLevel4Register4bit.h"
#include "Tests/Integration/IC/Tests/TestLevel4RingCounter4bit.h"
#include "Tests/Integration/IC/Tests/TestLevel4RippleAdder4bit.h"
#include "Tests/Integration/IC/Tests/TestLevel4RippleAlu4bit.h"
#include "Tests/Integration/IC/Tests/TestLevel4ShiftRegisterPiso.h"
#include "Tests/Integration/IC/Tests/TestLevel4ShiftRegisterSipo.h"
#include "Tests/Integration/IC/Tests/TestLevel5BarrelRotator.h"
#include "Tests/Integration/IC/Tests/TestLevel5BarrelShifter4bit.h"
#include "Tests/Integration/IC/Tests/TestLevel5ClockGatedDecoder.h"
#include "Tests/Integration/IC/Tests/TestLevel5Controller4bit.h"
#include "Tests/Integration/IC/Tests/TestLevel5InstructionDecoder4bit.h"
#include "Tests/Integration/IC/Tests/TestLevel5LoadableCounter4bit.h"
#include "Tests/Integration/IC/Tests/TestLevel5ModuloCounter4bit.h"
#include "Tests/Integration/IC/Tests/TestLevel5ProgramCounter4bit.h"
#include "Tests/Integration/IC/Tests/TestLevel5RegisterFile4x4.h"
#include "Tests/Integration/IC/Tests/TestLevel5RegisterFile8x8.h"
#include "Tests/Integration/IC/Tests/TestLevel6StackMemoryInterface.h"
#include "Tests/Integration/IC/Tests/TestLevel5UpDownCounter4bit.h"
#include "Tests/Integration/IC/Tests/TestLevel6Alu8bit.h"
#include "Tests/Integration/IC/Tests/TestLevel6ProgramCounter8bitArithmetic.h"
#include "Tests/Integration/IC/Tests/TestLevel6Ram8x8.h"
#include "Tests/Integration/IC/Tests/TestLevel6Register8bit.h"
#include "Tests/Integration/IC/Tests/TestLevel6RegisterFile8x8.h"
#include "Tests/Integration/IC/Tests/TestLevel6RippleAdder8bit.h"
#include "Tests/Integration/IC/Tests/TestLevel6StackPointer8bit.h"
#include "Tests/Integration/IC/Tests/TestLevel7Alu16bit.h"
#include "Tests/Integration/IC/Tests/TestLevel7CpuProgramCounter8bit.h"
#include "Tests/Integration/IC/Tests/TestLevel7DataForwardingUnit.h"
#include "Tests/Integration/IC/Tests/TestLevel7ExecutionDatapath.h"
#include "Tests/Integration/IC/Tests/TestLevel7FlagRegister.h"
#include "Tests/Integration/IC/Tests/TestLevel7InstructionDecoder8bit.h"
#include "Tests/Integration/IC/Tests/TestLevel7InstructionMemoryInterface.h"
#include "Tests/Integration/IC/Tests/TestLevel7InstructionRegister8bit.h"
#include "Tests/Integration/IC/Tests/TestLevel8DecodeStage.h"
#include "Tests/Integration/IC/Tests/TestLevel8ExecuteStage.h"
#include "Tests/Integration/IC/Tests/TestLevel8FetchStage.h"
#include "Tests/Integration/IC/Tests/TestLevel8MemoryStage.h"
#include "Tests/Integration/IC/Tests/TestLevel9Cpu16bitRisc.h"
#include "Tests/Integration/IC/Tests/TestLevel9FetchStage16bit.h"
#include "Tests/Integration/IC/Tests/TestLevel9MemoryStage16bit.h"
#include "Tests/Integration/IC/Tests/TestLevel9MultiCycleCpu8bit.h"
#include "Tests/Integration/IC/Tests/TestLevel9RegisterFile32x16.h"
#include "Tests/Integration/IC/Tests/TestLevel9SingleCycleCpu8bit.h"
// integration/ic/tests/tests_without_panda
#include "Tests/Integration/IC/Tests/TestsWithoutPanda/TestDecoder8to256.h"
#include "Tests/Integration/IC/Tests/TestsWithoutPanda/TestMemorySettlingTime.h"
#include "Tests/Integration/IC/Tests/TestsWithoutPanda/TestRamCell1bit.h"
#include "Tests/Integration/IC/Tests/TestsWithoutPanda/TestSequential.h"
// integration/logic
#include "Tests/Integration/Logic/TestMuxDemuxComprehensive.h"
// integration
#include "Tests/Integration/TestArduino.h"
#include "Tests/Integration/TestElementBodySnapshot.h"
#include "Tests/Integration/TestFeedback.h"
#include "Tests/Integration/TestFileDialogProvider.h"
#include "Tests/Integration/TestFiles.h"
#include "Tests/Integration/TestIc.h"
#include "Tests/Integration/TestICInline.h"
#include "Tests/Integration/TestIcPreviewSnapshot.h"
#include "Tests/Integration/TestLabelSnapshot.h"
#include "Tests/Integration/TestMainWindowGui.h"
#include "Tests/Integration/TestPointerSnapshot.h"
#include "Tests/Integration/TestPortLayoutSnapshot.h"
#include "Tests/Integration/TestSceneSnapshot.h"
#include "Tests/Integration/TestSimulation.h"
#include "Tests/Integration/TestSimulationTraceSnapshot.h"
#include "Tests/Integration/TestStackingSnapshot.h"
#include "Tests/Integration/TestSystemVerilogExport.h"
#include "Tests/Integration/TestWirePixelSnapshot.h"
#include "Tests/Integration/TestWorkspace.h"
#include "Tests/Integration/TestWorkspaceFileops.h"
// perf
#include "Tests/Perf/TestPerfProbe.h"
// resources
#include "Tests/Resources/TestIcons.h"
// system
#include "Tests/System/TestBewavedDolphinGui.h"
#include "Tests/System/TestWaveform.h"
// unit/codegen
#include "Tests/Unit/CodeGen/TestArduinoCodeGenUnit.h"
#include "Tests/Unit/CodeGen/TestCodeGenUtils.h"
#include "Tests/Unit/CodeGen/TestSystemVerilogCodeGenUnit.h"
// unit/commands
#include "Tests/Unit/Commands/TestCommands.h"
// unit/common
#include "Tests/Unit/Common/TestCommon.h"
#include "Tests/Unit/Common/TestEnums.h"
#include "Tests/Unit/Common/TestPortReaders.h"
#include "Tests/Unit/Common/TestPriorities.h"
#include "Tests/Unit/Common/TestRecentFiles.h"
#include "Tests/Unit/Common/TestSettings.h"
#include "Tests/Unit/Common/TestThemeManager.h"
// unit/core
#include "Tests/Unit/Core/TestApplication.h"
#include "Tests/Unit/Core/TestAudioService.h"
#include "Tests/Unit/Core/TestDragDropPayload.h"
#include "Tests/Unit/Core/TestExerciseTourResources.h"
#include "Tests/Unit/Core/TestExternalFilePath.h"
#include "Tests/Unit/Core/TestGoldens.h"
#include "Tests/Unit/Core/TestInstallRelativePaths.h"
#include "Tests/Unit/Core/TestNotifyCatch.h"
#include "Tests/Unit/Core/TestSettings.h"
#include "Tests/Unit/Core/TestUpdateChecker.h"
// unit/elements
#include "Tests/Unit/Elements/TestAppearanceKey.h"
#include "Tests/Unit/Elements/TestAudioBox.h"
#include "Tests/Unit/Elements/TestDemux.h"
#include "Tests/Unit/Elements/TestDisplay.h"
#include "Tests/Unit/Elements/TestDisplay7.h"
#include "Tests/Unit/Elements/TestElement.h"
#include "Tests/Unit/Elements/TestElementSerializer.h"
#include "Tests/Unit/Elements/TestIC.h"
#include "Tests/Unit/Elements/TestBuzzer.h"
#include "Tests/Unit/Elements/TestClock.h"
#include "Tests/Unit/Elements/TestClocksAdvanced.h"
#include "Tests/Unit/Elements/TestComponents.h"
#include "Tests/Unit/Elements/TestDisplays.h"
#include "Tests/Unit/Elements/TestElementAppearance.h"
#include "Tests/Unit/Elements/TestElementChanges.h"
#include "Tests/Unit/Elements/TestElementPresenters.h"
#include "Tests/Unit/Elements/TestElementLabel.h"
#include "Tests/Unit/Elements/TestElementPainter.h"
#include "Tests/Unit/Elements/TestElementPictures.h"
#include "Tests/Unit/Elements/TestElementProperties.h"
#include "Tests/Unit/Elements/TestFeatures.h"
#include "Tests/Unit/Elements/TestGeometry.h"
#include "Tests/Unit/Elements/TestElementAdvanced.h"
#include "Tests/Unit/Elements/TestICDefinition.h"
#include "Tests/Unit/Elements/TestICPreviewCache.h"
#include "Tests/Unit/Elements/TestICRegistry.h"
#include "Tests/Unit/Elements/TestInputElements.h"
#include "Tests/Unit/Elements/TestMux.h"
#include "Tests/Unit/Elements/TestInputRotary.h"
#include "Tests/Unit/Elements/TestLed.h"
#include "Tests/Unit/Elements/TestLogicGates.h"
#include "Tests/Unit/Elements/TestMultiplexing.h"
#include "Tests/Unit/Elements/TestParameters.h"
#include "Tests/Unit/Elements/TestSequentialLogic.h"
#include "Tests/Unit/Elements/TestTruthTable.h"
#include "Tests/Unit/Elements/TestWirelessNode.h"
// unit/exercise
#include "Tests/Unit/Exercise/TestExerciseEngine.h"
// unit/factory
#include "Tests/Unit/Factory/TestElementFactory.h"
// unit/logic
#include "Tests/Unit/Logic/TestElementLogic.h"
#include "Tests/Unit/Logic/TestElementLogicErrors.h"
#include "Tests/Unit/Logic/TestNodeLogic.h"
#include "Tests/Unit/Logic/TestStatusOps.h"
// unit/mcp
#include "Tests/Unit/MCP/TestBaseHandler.h"
#include "Tests/Unit/MCP/TestConnectionHandler.h"
#include "Tests/Unit/MCP/TestElementHandler.h"
#include "Tests/Unit/MCP/TestFileHandler.h"
#include "Tests/Unit/MCP/TestFileHandlerSecurity.h"
#include "Tests/Unit/MCP/TestHistoryHandler.h"
#include "Tests/Unit/MCP/TestICHandler.h"
#include "Tests/Unit/MCP/TestICHandlerSecurity.h"
#include "Tests/Unit/MCP/TestMCPProcessor.h"
#include "Tests/Unit/MCP/TestMCPValidator.h"
#include "Tests/Unit/MCP/TestServerInfoHandler.h"
#include "Tests/Unit/MCP/TestSimulationHandler.h"
#include "Tests/Unit/MCP/TestThemeHandler.h"
// unit/scene
#include "Tests/Unit/Scene/TestConnectionManager.h"
#include "Tests/Unit/Scene/TestConnectionValidity.h"
#include "Tests/Unit/Scene/TestElementOutline.h"
#include "Tests/Unit/Scene/TestGraphicsView.h"
#include "Tests/Unit/Scene/TestPropertyShortcutHandler.h"
#include "Tests/Unit/Scene/TestScene.h"
#include "Tests/Unit/Scene/TestSceneConnections.h"
#include "Tests/Unit/Scene/TestSceneDropHandler.h"
#include "Tests/Unit/Scene/TestSceneState.h"
#include "Tests/Unit/Scene/TestSceneUndoredo.h"
#include "Tests/Unit/Scene/TestWorkspace.h"
// unit/serialization
#include "Tests/Unit/Serialization/TestDolphinClipboard.h"
#include "Tests/Unit/Serialization/TestDolphinEdits.h"
#include "Tests/Unit/Serialization/TestDolphinExporter.h"
#include "Tests/Unit/Serialization/TestDolphinFile.h"
#include "Tests/Unit/Serialization/TestDolphinModelBuilder.h"
#include "Tests/Unit/Serialization/TestDolphinSerializer.h"
#include "Tests/Unit/Serialization/TestDolphinZoom.h"
#include "Tests/Unit/Serialization/TestFileUtils.h"
#include "Tests/Unit/Serialization/TestRecentFiles.h"
#include "Tests/Unit/Serialization/TestSerialization.h"
#include "Tests/Unit/Serialization/TestSignalDelegate.h"
#include "Tests/Unit/Serialization/TestWaveformSimulator.h"
// unit/simulation
#include "Tests/Unit/Simulation/TestDanglingPointer.h"
#include "Tests/Unit/Simulation/TestRandomCircuit.h"
#include "Tests/Unit/Simulation/TestReferenceKernels.h"
#include "Tests/Unit/Simulation/TestReferenceNetlist.h"
#include "Tests/Unit/Simulation/TestReferenceSimulator.h"
#include "Tests/Unit/Simulation/TestSimulation.h"
#include "Tests/Unit/Simulation/TestSimulationBlocker.h"
// unit/tour
#include "Tests/Unit/Tour/TestTourEngine.h"
// unit/ui
#include "Tests/Unit/Ui/TestCircuitExporter.h"
#include "Tests/Unit/Ui/TestDialogs.h"
#include "Tests/Unit/Ui/TestElementContextMenu.h"
#include "Tests/Unit/Ui/TestElementEditor.h"
#include "Tests/Unit/Ui/TestElementPalette.h"
#include "Tests/Unit/Ui/TestElementTabNavigator.h"
#include "Tests/Unit/Ui/TestExportController.h"
#include "Tests/Unit/Ui/TestFileDialogProvider.h"
#include "Tests/Unit/Ui/TestICController.h"
#include "Tests/Unit/Ui/TestICDropZone.h"
#include "Tests/Unit/Ui/TestLabeledSlider.h"
#include "Tests/Unit/Ui/TestLanguageManager.h"
#include "Tests/Unit/Ui/TestMinimapWidget.h"
#include "Tests/Unit/Ui/TestSceneUiBinder.h"
#include "Tests/Unit/Ui/TestSelectionCapabilities.h"
#include "Tests/Unit/Ui/TestTrashButton.h"
#include "Tests/Unit/Ui/TestUpdateController.h"
#include "Tests/Unit/Ui/TestWorkspaceManager.h"
// unit/wiring
#include "Tests/Unit/Wiring/TestConnection.h"
#include "Tests/Unit/Wiring/TestConnections.h"
#include "Tests/Unit/Wiring/TestConnectionSerialization.h"
#include "Tests/Unit/Wiring/TestPort.h"

int main(int argc, char **argv)
{
    installPresenters();
    return runTestSuite(argc, argv, {
        {"TestCPUAlu", []() -> QObject * { return new TestCPUAlu; }},
        {"TestCPUBranch", []() -> QObject * { return new TestCPUBranch; }},
        {"TestCPUControlUnit", []() -> QObject * { return new TestCPUControlUnit; }},
        {"TestCPUDecoders", []() -> QObject * { return new TestCPUDecoders; }},
        {"TestCPUInstructionExecute", []() -> QObject * { return new TestCPUInstructionExecute; }},
        {"TestCPUInstructionFetch", []() -> QObject * { return new TestCPUInstructionFetch; }},
        {"TestCPUIntegration", []() -> QObject * { return new TestCPUIntegration; }},
        {"TestCPUMemoryInterface", []() -> QObject * { return new TestCPUMemoryInterface; }},
        {"TestCPUProgramCounter", []() -> QObject * { return new TestCPUProgramCounter; }},
        {"TestCPURegisterBank", []() -> QObject * { return new TestCPURegisterBank; }},
        {"TestCPURegisters", []() -> QObject * { return new TestCPURegisters; }},
        {"TestICFixtureLayout", []() -> QObject * { return new TestICFixtureLayout; }},
        {"TestLevel1DFlipFlop", []() -> QObject * { return new TestLevel1DFlipFlop; }},
        {"TestLevel1DLatch", []() -> QObject * { return new TestLevel1DLatch; }},
        {"TestLevel1JKFlipFlop", []() -> QObject * { return new TestLevel1JKFlipFlop; }},
        {"TestLevel1SRLatch", []() -> QObject * { return new TestLevel1SRLatch; }},
        {"TestLevel2Decoder2To4", []() -> QObject * { return new TestLevel2Decoder2To4; }},
        {"TestLevel2Decoder3To8", []() -> QObject * { return new TestLevel2Decoder3To8; }},
        {"TestLevel2Decoder4To16", []() -> QObject * { return new TestLevel2Decoder4To16; }},
        {"TestLevel2Decoder5To32", []() -> QObject * { return new TestLevel2Decoder5To32; }},
        {"TestLevel2FullAdder1Bit", []() -> QObject * { return new TestLevel2FullAdder1Bit; }},
        {"TestLevel2HalfAdder", []() -> QObject * { return new TestLevel2HalfAdder; }},
        {"TestLevel2MUX2To1", []() -> QObject * { return new TestLevel2MUX2To1; }},
        {"TestLevel2MUX4To1", []() -> QObject * { return new TestLevel2MUX4To1; }},
        {"TestLevel2MUX8To1", []() -> QObject * { return new TestLevel2MUX8To1; }},
        {"TestLevel2ParityChecker", []() -> QObject * { return new TestLevel2ParityChecker; }},
        {"TestLevel2ParityGenerator", []() -> QObject * { return new TestLevel2ParityGenerator; }},
        {"TestLevel2PriorityEncoder8To3", []() -> QObject * { return new TestLevel2PriorityEncoder8To3; }},
        {"TestLevel2PriorityMUX3To1", []() -> QObject * { return new TestLevel2PriorityMUX3To1; }},
        {"TestLevel3ALUSelector5Way", []() -> QObject * { return new TestLevel3ALUSelector5Way; }},
        {"TestLevel3BCD7SegmentDecoder", []() -> QObject * { return new TestLevel3BCD7SegmentDecoder; }},
        {"TestLevel3Comparator4Bit", []() -> QObject * { return new TestLevel3Comparator4Bit; }},
        {"TestLevel3Comparator4BitEquality", []() -> QObject * { return new TestLevel3Comparator4BitEquality; }},
        {"TestLevel3Register1Bit", []() -> QObject * { return new TestLevel3Register1Bit; }},
        {"TestLevel4BinaryCounter4Bit", []() -> QObject * { return new TestLevel4BinaryCounter4Bit; }},
        {"TestLevel4BusMUX4Bit", []() -> QObject * { return new TestLevel4BusMUX4Bit; }},
        {"TestLevel4BusMUX8Bit", []() -> QObject * { return new TestLevel4BusMUX8Bit; }},
        {"TestLevel4Comparator4Bit", []() -> QObject * { return new TestLevel4Comparator4Bit; }},
        {"TestLevel4JohnsonCounter4Bit", []() -> QObject * { return new TestLevel4JohnsonCounter4Bit; }},
        {"TestLevel4RAM4X1", []() -> QObject * { return new TestLevel4RAM4X1; }},
        {"TestLevel4RAM8X1", []() -> QObject * { return new TestLevel4RAM8X1; }},
        {"TestLevel4Register4Bit", []() -> QObject * { return new TestLevel4Register4Bit; }},
        {"TestLevel4RingCounter4Bit", []() -> QObject * { return new TestLevel4RingCounter4Bit; }},
        {"TestLevel4RippleAdder4Bit", []() -> QObject * { return new TestLevel4RippleAdder4Bit; }},
        {"TestLevel4RippleALU4Bit", []() -> QObject * { return new TestLevel4RippleALU4Bit; }},
        {"TestLevel4ShiftRegisterPISO", []() -> QObject * { return new TestLevel4ShiftRegisterPISO; }},
        {"TestLevel4ShiftRegisterSIPO", []() -> QObject * { return new TestLevel4ShiftRegisterSIPO; }},
        {"TestLevel5BarrelRotator", []() -> QObject * { return new TestLevel5BarrelRotator; }},
        {"TestLevel5BarrelShifter4Bit", []() -> QObject * { return new TestLevel5BarrelShifter4Bit; }},
        {"TestLevel5ClockGatedDecoder", []() -> QObject * { return new TestLevel5ClockGatedDecoder; }},
        {"TestLevel5Controller4Bit", []() -> QObject * { return new TestLevel5Controller4Bit; }},
        {"TestLevel5InstructionDecoder4Bit", []() -> QObject * { return new TestLevel5InstructionDecoder4Bit; }},
        {"TestLevel5LoadableCounter4Bit", []() -> QObject * { return new TestLevel5LoadableCounter4Bit; }},
        {"TestLevel5ModuloCounter4Bit", []() -> QObject * { return new TestLevel5ModuloCounter4Bit; }},
        {"TestLevel5ProgramCounter4Bit", []() -> QObject * { return new TestLevel5ProgramCounter4Bit; }},
        {"TestLevel5RegisterFile4X4", []() -> QObject * { return new TestLevel5RegisterFile4X4; }},
        {"TestLevel5RegisterFile8X8", []() -> QObject * { return new TestLevel5RegisterFile8X8; }},
        {"TestLevel6StackMemoryInterface", []() -> QObject * { return new TestLevel6StackMemoryInterface; }},
        {"TestLevel5UpDownCounter4Bit", []() -> QObject * { return new TestLevel5UpDownCounter4Bit; }},
        {"TestLevel6ALU8Bit", []() -> QObject * { return new TestLevel6ALU8Bit; }},
        {"TestLevel6ProgramCounter8BitArithmetic", []() -> QObject * { return new TestLevel6ProgramCounter8BitArithmetic; }},
        {"TestLevel6RAM8X8", []() -> QObject * { return new TestLevel6RAM8X8; }},
        {"TestLevel6Register8Bit", []() -> QObject * { return new TestLevel6Register8Bit; }},
        {"TestLevel6RegisterFile8X8", []() -> QObject * { return new TestLevel6RegisterFile8X8; }},
        {"TestLevel6RippleAdder8Bit", []() -> QObject * { return new TestLevel6RippleAdder8Bit; }},
        {"TestLevel6StackPointer8Bit", []() -> QObject * { return new TestLevel6StackPointer8Bit; }},
        {"TestLevel7ALU16Bit", []() -> QObject * { return new TestLevel7ALU16Bit; }},
        {"TestLevel7CPUProgramCounter8Bit", []() -> QObject * { return new TestLevel7CPUProgramCounter8Bit; }},
        {"TestLevel7DataForwardingUnit", []() -> QObject * { return new TestLevel7DataForwardingUnit; }},
        {"TestLevel7ExecutionDatapath", []() -> QObject * { return new TestLevel7ExecutionDatapath; }},
        {"TestLevel7FlagRegister", []() -> QObject * { return new TestLevel7FlagRegister; }},
        {"TestLevel7InstructionDecoder8Bit", []() -> QObject * { return new TestLevel7InstructionDecoder8Bit; }},
        {"TestLevel7InstructionMemoryInterface", []() -> QObject * { return new TestLevel7InstructionMemoryInterface; }},
        {"TestLevel7InstructionRegister8Bit", []() -> QObject * { return new TestLevel7InstructionRegister8Bit; }},
        {"TestLevel8DecodeStage", []() -> QObject * { return new TestLevel8DecodeStage; }},
        {"TestLevel8ExecuteStage", []() -> QObject * { return new TestLevel8ExecuteStage; }},
        {"TestLevel8FetchStage", []() -> QObject * { return new TestLevel8FetchStage; }},
        {"TestLevel8MemoryStage", []() -> QObject * { return new TestLevel8MemoryStage; }},
        {"TestLevel9CPU16BitRISC", []() -> QObject * { return new TestLevel9CPU16BitRISC; }},
        {"TestLevel9FetchStage16Bit", []() -> QObject * { return new TestLevel9FetchStage16Bit; }},
        {"TestLevel9MemoryStage16Bit", []() -> QObject * { return new TestLevel9MemoryStage16Bit; }},
        {"TestLevel9MultiCycleCPU8Bit", []() -> QObject * { return new TestLevel9MultiCycleCPU8Bit; }},
        {"TestLevel9RegisterFile32X16", []() -> QObject * { return new TestLevel9RegisterFile32X16; }},
        {"TestLevel9SingleCycleCPU8Bit", []() -> QObject * { return new TestLevel9SingleCycleCPU8Bit; }},
        {"TestDecoder8To256", []() -> QObject * { return new TestDecoder8To256; }},
        {"TestMemorySettlingTime", []() -> QObject * { return new TestMemorySettlingTime; }},
        {"TestRAMCell1Bit", []() -> QObject * { return new TestRAMCell1Bit; }},
        {"TestSequential", []() -> QObject * { return new TestSequential; }},
        {"TestMUXDEMUXComprehensive", []() -> QObject * { return new TestMUXDEMUXComprehensive; }},
        {"TestArduino", []() -> QObject * { return new TestArduino; }},
        {"TestElementBodySnapshot", []() -> QObject * { return new TestElementBodySnapshot; }},
        {"TestFeedback", []() -> QObject * { return new TestFeedback; }},
        {"TestFileDialogProvider", []() -> QObject * { return new TestFileDialogProvider; }},
        {"TestFiles", []() -> QObject * { return new TestFiles; }},
        {"TestIC", []() -> QObject * { return new TestIC; }},
        {"TestICInline", []() -> QObject * { return new TestICInline; }},
        {"TestIcPreviewSnapshot", []() -> QObject * { return new TestIcPreviewSnapshot; }},
        {"TestMainWindowGui", []() -> QObject * { return new TestMainWindowGui; }},
        {"TestLabelSnapshot", []() -> QObject * { return new TestLabelSnapshot; }},
        {"TestPointerSnapshot", []() -> QObject * { return new TestPointerSnapshot; }},
        {"TestPortLayoutSnapshot", []() -> QObject * { return new TestPortLayoutSnapshot; }},
        {"TestSceneSnapshot", []() -> QObject * { return new TestSceneSnapshot; }},
        {"TestSimulation", []() -> QObject * { return new TestSimulation; }},
        {"TestSimulationTraceSnapshot", []() -> QObject * { return new TestSimulationTraceSnapshot; }},
        {"TestStackingSnapshot", []() -> QObject * { return new TestStackingSnapshot; }},
        {"TestSystemVerilogExport", []() -> QObject * { return new TestSystemVerilogExport; }},
        {"TestWirePixelSnapshot", []() -> QObject * { return new TestWirePixelSnapshot; }},
        {"TestWorkspace", []() -> QObject * { return new TestWorkspace; }},
        {"TestWorkspaceFileops", []() -> QObject * { return new TestWorkspaceFileops; }},
        {"TestPerfProbe", []() -> QObject * { return new TestPerfProbe; }},
        {"TestIcons", []() -> QObject * { return new TestIcons; }},
        {"TestWaveform", []() -> QObject * { return new TestWaveform; }},
        {"TestBewavedDolphinGui", []() -> QObject * { return new TestBewavedDolphinGui; }},
        {"TestArduinoCodeGenUnit", []() -> QObject * { return new TestArduinoCodeGenUnit; }},
        {"TestCodeGenUtils", []() -> QObject * { return new TestCodeGenUtils; }},
        {"TestSystemVerilogCodeGenUnit", []() -> QObject * { return new TestSystemVerilogCodeGenUnit; }},
        {"TestCommands", []() -> QObject * { return new TestCommands; }},
        {"TestCommon", []() -> QObject * { return new TestCommon; }},
        {"TestEnums", []() -> QObject * { return new TestEnums; }},
        {"TestPortReaders", []() -> QObject * { return new TestPortReaders; }},
        {"TestPriorities", []() -> QObject * { return new TestPriorities; }},
        {"TestRecentFiles", []() -> QObject * { return new TestRecentFiles; }},
        {"TestSettings", []() -> QObject * { return new TestSettings; }},
        {"TestThemeManager", []() -> QObject * { return new TestThemeManager; }},
        {"TestCoreSettings", []() -> QObject * { return new TestCoreSettings; }},
        {"TestExerciseTourResources", []() -> QObject * { return new TestExerciseTourResources; }},
        {"TestExternalFilePath", []() -> QObject * { return new TestExternalFilePath; }},
        {"TestGoldens", []() -> QObject * { return new TestGoldens; }},
        {"TestInstallRelativePaths", []() -> QObject * { return new TestInstallRelativePaths; }},
        {"TestExerciseEngine", []() -> QObject * { return new TestExerciseEngine; }},
        {"TestUpdateChecker", []() -> QObject * { return new TestUpdateChecker; }},
        {"TestApplication", []() -> QObject * { return new TestApplication; }},
        {"TestAudioService", []() -> QObject * { return new TestAudioService; }},
        {"TestDragDropPayload", []() -> QObject * { return new TestDragDropPayload; }},
        {"TestNotifyCatch", []() -> QObject * { return new TestNotifyCatch; }},
        {"TestAppearanceKey", []() -> QObject * { return new TestAppearanceKey; }},
        {"TestAudioBox", []() -> QObject * { return new TestAudioBox; }},
        {"TestBuzzer", []() -> QObject * { return new TestBuzzer; }},
        {"TestDemux", []() -> QObject * { return new TestDemux; }},
        {"TestDisplay", []() -> QObject * { return new TestDisplay; }},
        {"TestDisplay7", []() -> QObject * { return new TestDisplay7; }},
        {"TestElement", []() -> QObject * { return new TestElement; }},
        {"TestElementSerializer", []() -> QObject * { return new TestElementSerializer; }},
        {"TestICUnit", []() -> QObject * { return new TestICUnit; }},
        {"TestClock", []() -> QObject * { return new TestClock; }},
        {"TestClocksAdvanced", []() -> QObject * { return new TestClocksAdvanced; }},
        {"TestComponents", []() -> QObject * { return new TestComponents; }},
        {"TestDisplays", []() -> QObject * { return new TestDisplays; }},
        {"TestElementAppearance", []() -> QObject * { return new TestElementAppearance; }},
        {"TestElementChanges", []() -> QObject * { return new TestElementChanges; }},
        {"TestElementPresenters", []() -> QObject * { return new TestElementPresenters; }},
        {"TestElementContextMenu", []() -> QObject * { return new TestElementContextMenu; }},
        {"TestElementEditor", []() -> QObject * { return new TestElementEditor; }},
        {"TestElementLabel", []() -> QObject * { return new TestElementLabel; }},
        {"TestElementPainter", []() -> QObject * { return new TestElementPainter; }},
        {"TestElementPictures", []() -> QObject * { return new TestElementPictures; }},
        {"TestElementProperties", []() -> QObject * { return new TestElementProperties; }},
        {"TestElementTabNavigator", []() -> QObject * { return new TestElementTabNavigator; }},
        {"TestExportController", []() -> QObject * { return new TestExportController; }},
        {"TestFeatures", []() -> QObject * { return new TestFeatures; }},
        {"TestGeometry", []() -> QObject * { return new TestGeometry; }},
        {"TestWirelessNode", []() -> QObject * { return new TestWirelessNode; }},
        {"TestElementAdvanced", []() -> QObject * { return new TestElementAdvanced; }},
        {"TestInputElements", []() -> QObject * { return new TestInputElements; }},
        {"TestInputRotary", []() -> QObject * { return new TestInputRotary; }},
        {"TestLED", []() -> QObject * { return new TestLED; }},
        {"TestLogicGates", []() -> QObject * { return new TestLogicGates; }},
        {"TestMultiplexing", []() -> QObject * { return new TestMultiplexing; }},
        {"TestMux", []() -> QObject * { return new TestMux; }},
        {"TestParameters", []() -> QObject * { return new TestParameters; }},
        {"TestSequentialLogic", []() -> QObject * { return new TestSequentialLogic; }},
        {"TestTruthTable", []() -> QObject * { return new TestTruthTable; }},
        {"TestICDefinition", []() -> QObject * { return new TestICDefinition; }},
        {"TestICPreviewCache", []() -> QObject * { return new TestICPreviewCache; }},
        {"TestICRegistry", []() -> QObject * { return new TestICRegistry; }},
        {"TestElementFactory", []() -> QObject * { return new TestElementFactory; }},
        {"TestElementLogic", []() -> QObject * { return new TestElementLogic; }},
        {"TestElementLogicErrors", []() -> QObject * { return new TestElementLogicErrors; }},
        {"TestNodeLogic", []() -> QObject * { return new TestNodeLogic; }},
        {"TestStatusOps", []() -> QObject * { return new TestStatusOps; }},
        {"TestICHandlerSecurity", []() -> QObject * { return new TestICHandlerSecurity; }},
        {"TestICHandler", []() -> QObject * { return new TestICHandler; }},
        {"TestFileHandler", []() -> QObject * { return new TestFileHandler; }},
        {"TestFileHandlerSecurity", []() -> QObject * { return new TestFileHandlerSecurity; }},
        {"TestHistoryHandler", []() -> QObject * { return new TestHistoryHandler; }},
        {"TestMCPProcessor", []() -> QObject * { return new TestMCPProcessor; }},
        {"TestMCPValidator", []() -> QObject * { return new TestMCPValidator; }},
        {"TestServerInfoHandler", []() -> QObject * { return new TestServerInfoHandler; }},
        {"TestSimulationHandler", []() -> QObject * { return new TestSimulationHandler; }},
        {"TestThemeHandler", []() -> QObject * { return new TestThemeHandler; }},
        {"TestConnectionHandler", []() -> QObject * { return new TestConnectionHandler; }},
        {"TestElementHandler", []() -> QObject * { return new TestElementHandler; }},
        {"TestBaseHandler", []() -> QObject * { return new TestBaseHandler; }},
        {"TestConnectionSerialization", []() -> QObject * { return new TestConnectionSerialization; }},
        {"TestConnections", []() -> QObject * { return new TestConnections; }},
        {"TestConnectionManager", []() -> QObject * { return new TestConnectionManager; }},
        {"TestConnectionValidity", []() -> QObject * { return new TestConnectionValidity; }},
        {"TestElementOutline", []() -> QObject * { return new TestElementOutline; }},
        {"TestGraphicsView", []() -> QObject * { return new TestGraphicsView; }},
        {"TestScene", []() -> QObject * { return new TestScene; }},
        {"TestSceneConnections", []() -> QObject * { return new TestSceneConnections; }},
        {"TestSceneDropHandler", []() -> QObject * { return new TestSceneDropHandler; }},
        {"TestSceneState", []() -> QObject * { return new TestSceneState; }},
        {"TestSceneUndoredo", []() -> QObject * { return new TestSceneUndoredo; }},
        {"TestPropertyShortcutHandler", []() -> QObject * { return new TestPropertyShortcutHandler; }},
        {"TestWorkspaceUnit", []() -> QObject * { return new TestWorkspaceUnit; }},
        {"TestDolphinClipboard", []() -> QObject * { return new TestDolphinClipboard; }},
        {"TestDolphinEdits", []() -> QObject * { return new TestDolphinEdits; }},
        {"TestDolphinExporter", []() -> QObject * { return new TestDolphinExporter; }},
        {"TestDolphinFile", []() -> QObject * { return new TestDolphinFile; }},
        {"TestDolphinModelBuilder", []() -> QObject * { return new TestDolphinModelBuilder; }},
        {"TestDolphinSerializer", []() -> QObject * { return new TestDolphinSerializer; }},
        {"TestDolphinZoom", []() -> QObject * { return new TestDolphinZoom; }},
        {"TestFileUtils", []() -> QObject * { return new TestFileUtils; }},
        {"TestRecentFilesUnit", []() -> QObject * { return new TestRecentFilesUnit; }},
        {"TestSerialization", []() -> QObject * { return new TestSerialization; }},
        {"TestSignalDelegate", []() -> QObject * { return new TestSignalDelegate; }},
        {"TestWaveformSimulator", []() -> QObject * { return new TestWaveformSimulator; }},
        {"TestConnection", []() -> QObject * { return new TestConnection; }},
        {"TestPort", []() -> QObject * { return new TestPort; }},
        {"TestSimulationUnit", []() -> QObject * { return new TestSimulationUnit; }},
        {"TestSimulationBlocker", []() -> QObject * { return new TestSimulationBlocker; }},
        {"TestTourEngine", []() -> QObject * { return new TestTourEngine; }},
        {"TestDanglingPointer", []() -> QObject * { return new TestDanglingPointer; }},
        {"TestRandomCircuit", []() -> QObject * { return new TestRandomCircuit; }},
        {"TestReferenceKernels", []() -> QObject * { return new TestReferenceKernels; }},
        {"TestReferenceNetlist", []() -> QObject * { return new TestReferenceNetlist; }},
        {"TestReferenceSimulator", []() -> QObject * { return new TestReferenceSimulator; }},
        {"TestCircuitExporter", []() -> QObject * { return new TestCircuitExporter; }},
        {"TestDialogs", []() -> QObject * { return new TestDialogs; }},
        {"TestElementPalette", []() -> QObject * { return new TestElementPalette; }},
        {"TestFileDialogProviderUnit", []() -> QObject * { return new TestFileDialogProviderUnit; }},
        {"TestICController", []() -> QObject * { return new TestICController; }},
        {"TestICDropZone", []() -> QObject * { return new TestICDropZone; }},
        {"TestLabeledSlider", []() -> QObject * { return new TestLabeledSlider; }},
        {"TestLanguageManager", []() -> QObject * { return new TestLanguageManager; }},
        {"TestMinimapWidget", []() -> QObject * { return new TestMinimapWidget; }},
        {"TestSceneUiBinder", []() -> QObject * { return new TestSceneUiBinder; }},
        {"TestSelectionCapabilities", []() -> QObject * { return new TestSelectionCapabilities; }},
        {"TestTrashButton", []() -> QObject * { return new TestTrashButton; }},
        {"TestUpdateController", []() -> QObject * { return new TestUpdateController; }},
        {"TestWorkspaceManager", []() -> QObject * { return new TestWorkspaceManager; }},
    });
}
