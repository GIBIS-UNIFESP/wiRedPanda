#!/usr/bin/env python3
"""
Logic Gates Tests

Tests for logic gate functionality including:
- AND gate truth table validation
- OR gate truth table validation
- XOR gate truth table validation
- NOT gate analysis and waveform testing
- Logic gate type coverage validation

MCP test implementation
"""

from collections.abc import Awaitable, Callable
from typing import Any

from beartype import beartype

# Import base infrastructure
from tests.mcp_test_base import MCPTestBase
from tests.mcp_test_fixtures import make_two_input_gate_circuit


class LogicGateTests(MCPTestBase):
    """Tests for logic gate operations and truth table validation"""

    CATEGORY_NAME = "LOGIC GATE"

    def tests(self) -> list[Callable[[], Awaitable[bool]]]:
        return [
            self.test_logic_gate_and,
            self.test_logic_gate_or,
            self.test_logic_gate_xor,
            self.test_logic_gate_unconnected_input_reads_unknown,
            # self.test_missing_logic_gate_types,
            # self.test_waveform_not_gate_analysis,
        ]

    # ==================== SHARED HELPER ====================

    async def _test_two_input_gate(
        self,
        gate_type: str,
        truth_table: list[dict[str, Any]],
        gate_name: str,
    ) -> bool:
        """Validate a 2-input logic gate against its truth table."""
        print(f"\nTesting 2-input {gate_name}...")

        circuit = make_two_input_gate_circuit(gate_type)

        mapping = await self.create_circuit_from_spec(circuit)
        if len(mapping) != 4:
            print(f"❌ {gate_name} circuit creation failed")
            print(f"   Expected 4 elements, got {len(mapping)}")
            return False

        resp = await self.send_command("simulation_control", {"action": "start"})
        if not await self.assert_success(resp, f"Start {gate_name} simulation"):
            return False

        inputs = [mapping[1], mapping[2]]  # A, B
        outputs = [mapping[4]]  # OUT

        validation_result = await self.validate_truth_table(inputs, outputs, truth_table, gate_name)
        if validation_result:
            self.infrastructure.output.success(f"✅ {gate_name} truth table validation passed")

        return validation_result

    # ==================== TEST METHODS ====================

    @beartype
    async def test_logic_gate_and(self) -> bool:
        """Test AND gate truth table validation"""
        print("\n=== AND Gate Truth Table Test ===")
        return await self._test_two_input_gate(
            "And",
            [
                {"inputs": [False, False], "outputs": [False]},  # 0 AND 0 = 0
                {"inputs": [False, True], "outputs": [False]},  # 0 AND 1 = 0
                {"inputs": [True, False], "outputs": [False]},  # 1 AND 0 = 0
                {"inputs": [True, True], "outputs": [True]},  # 1 AND 1 = 1
            ],
            "AND gate",
        )

    @beartype
    async def test_logic_gate_or(self) -> bool:
        """Test OR gate truth table validation"""
        print("\n=== OR Gate Truth Table Test ===")
        return await self._test_two_input_gate(
            "Or",
            [
                {"inputs": [False, False], "outputs": [False]},  # 0 OR 0 = 0
                {"inputs": [False, True], "outputs": [True]},  # 0 OR 1 = 1
                {"inputs": [True, False], "outputs": [True]},  # 1 OR 0 = 1
                {"inputs": [True, True], "outputs": [True]},  # 1 OR 1 = 1
            ],
            "OR gate",
        )

    @beartype
    async def test_logic_gate_xor(self) -> bool:
        """Test XOR gate truth table validation"""
        print("\n=== XOR Gate Truth Table Test ===")
        return await self._test_two_input_gate(
            "Xor",
            [
                {"inputs": [False, False], "outputs": [False]},  # 0 XOR 0 = 0
                {"inputs": [False, True], "outputs": [True]},  # 0 XOR 1 = 1
                {"inputs": [True, False], "outputs": [True]},  # 1 XOR 0 = 1
                {"inputs": [True, True], "outputs": [False]},  # 1 XOR 1 = 0
            ],
            "XOR gate",
        )

    @beartype
    async def test_logic_gate_unconnected_input_reads_unknown(self) -> bool:
        """An And whose second input is unconnected: the output reads its four-state status, Unknown included"""
        print("\n=== AND Gate With An Unconnected Input Test ===")
        circuit = {
            "elements": [
                {"id": 1, "type": "InputButton", "x": 100, "y": 100, "label": "A"},
                {"id": 2, "type": "And", "x": 300, "y": 150},
                {"id": 3, "type": "Led", "x": 500, "y": 150, "label": "OUT"},
            ],
            "connections": [
                {"source": 1, "target": 2, "source_port": 0, "target_port": 0},
                {"source": 2, "target": 3, "source_port": 0, "target_port": 0},
            ],
        }
        mapping = await self.create_circuit_from_spec(circuit)
        if len(mapping) != 3:
            print(f"❌ AND gate with an unconnected input: expected 3 elements, got {len(mapping)}")
            return False

        resp = await self.send_command("simulation_control", {"action": "start"})
        if not await self.assert_success(resp, "Start AND gate with an unconnected input"):
            return False

        # The unconnected input is Unknown: a low input decides the And, and a high one leaves it Unknown
        return await self.validate_truth_table(
            [mapping[1]],
            [mapping[3]],
            [
                {"inputs": [False], "outputs": [False]},
                {"inputs": [True], "outputs": ["unknown"]},
            ],
            "AND gate with an unconnected input",
        )
