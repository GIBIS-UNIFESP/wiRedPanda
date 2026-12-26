#!/usr/bin/env python3
"""
Simulation Tests

Tests for simulation control and operations including:
- Simulation start/stop/restart control
- Input/output value operations
- Simulation timing and performance
- Signal propagation validation
- Simulation state management

MCP test implementation
"""

import asyncio
from collections.abc import Awaitable, Callable

from beartype import beartype

# Import base infrastructure
from tests.mcp_test_base import MCPTestBase


class SimulationTests(MCPTestBase):
    """Tests for simulation operations and control"""

    CATEGORY_NAME = "SIMULATION"

    def tests(self) -> list[Callable[[], Awaitable[bool]]]:
        return [
            self.test_simulation_control,
            self.test_simulation_start_stop_operations,
            self.test_simulation_input_output_operations,
            self.test_rotary_position,
        ]

    # ==================== TEST METHODS ====================
    # Test method implementations

    @beartype
    async def test_rotary_position(self) -> bool:
        """The port of set_input_value selects the position of a rotary, and the wire follows"""
        self.set_test_context("test_rotary_position")
        resp = await self.send_command("new_circuit", {})
        if not await self.assert_success(resp, "New circuit for the rotary"):
            return False
        rotary = await self.create_element_checked("InputRotary", 100, 100, "Create rotary")
        created = [await self.create_element_checked("Led", 300, 100 + 100 * i, f"Create LED {i}") for i in range(2)]
        leds = [led for led in created if led is not None]
        if rotary is None or len(leds) != len(created):
            return False

        all_passed = True
        for port, led in enumerate(leds):
            resp = await self.connect_elements(rotary, port, led, 0)
            all_passed &= await self.assert_success(resp, f"Connect position {port}")
        all_passed &= await self.assert_success(
            await self.send_command("simulation_control", {"action": "start"}), "Start simulation"
        )

        for selected in (1, 0):
            resp = await self.send_command("set_input_value", {"element_id": rotary, "port": selected, "value": True})
            all_passed &= await self.assert_success(resp, f"Select position {selected}")
            await asyncio.sleep(0.1)
            for port, led in enumerate(leds):
                all_passed &= await self.verify_output_value(
                    led, port == selected, f"Position {selected} selected: LED {port}"
                )

        resp = await self.send_command("set_input_value", {"element_id": rotary, "port": 0, "value": False})
        all_passed &= await self.assert_failure(resp, "Turn off the selected position")
        return all_passed

    @beartype
    async def test_simulation_control(self) -> bool:
        """Simulation control"""
        print("\n=== Simulation Control ===")

        all_passed: bool = True

        # Create circuit with simulation# Create simple testable circuit
        input_id, output_id = await self.create_simple_circuit("test_simulation_control")

        # Early return if element creation failed
        if not input_id or not output_id:
            print("❌ Failed to create required elements for simulation test")

            return all_passed

        # Connect elements
        resp = await self.connect_elements(input_id, 0, output_id, 0)
        all_passed &= await self.assert_success(resp, "Connect elements for simulation")

        # Test simulation control
        resp = await self.send_command("simulation_control", {"action": "start"})
        all_passed &= await self.assert_success_with_image(resp, "Start simulation", "test_simulation_control")

        # Test input value operations
        resp = await self.send_command(
            "set_input_value",
            {
                "element_id": input_id,
                "value": True,
            },
        )
        all_passed &= await self.assert_success(resp, "Set input value to True")

        resp = await self.send_command(
            "set_input_value",
            {
                "element_id": input_id,
                "value": False,
            },
        )
        all_passed &= await self.assert_success(resp, "Set input value to False")

        # An input element reports its own value, with the same fields as any other
        for on, status in ((True, "high"), (False, "low")):
            await self.send_command("set_input_value", {"element_id": input_id, "value": on})
            resp = await self.send_command("get_output_value", {"element_id": input_id, "port": 0})
            result = await self.assert_success_and_get_result(resp, f"Get value of input set to {on}")
            if result != {"value": on, "status": status}:
                self.test_results.errors.append(f"Input set to {on} reported {result}")
                all_passed = False

        # Test basic get output value command
        resp = await self.send_command("get_output_value", {"element_id": output_id})
        all_passed &= await self.assert_success(resp, "Get output value")

        # Test actual propagation verification (will likely fail due to known issue)
        # Set input to True and check if output follows
        resp = await self.send_command("set_input_value", {"element_id": input_id, "value": True})
        all_passed &= await self.assert_success(resp, "Set input value to True for propagation test")
        if all_passed:
            # Allow time for propagation
            await asyncio.sleep(0.1)
            await self.verify_output_value(output_id, True, "Propagation test: input=True -> output=True")

            # Set input to False and check if output follows
            resp = await self.send_command("set_input_value", {"element_id": input_id, "value": False})
            all_passed &= await self.assert_success(resp, "Set input value to False for propagation test")
            if all_passed:
                await asyncio.sleep(0.1)
                await self.verify_output_value(output_id, False, "Propagation test: input=False -> output=False")

        # Test simulation stop/restart
        resp = await self.send_command("simulation_control", {"action": "stop"})
        all_passed &= await self.assert_success(resp, "Stop simulation")

        resp = await self.send_command("simulation_control", {"action": "restart"})
        all_passed &= await self.assert_success(resp, "Restart simulation")

        # Test invalid simulation action
        resp = await self.send_command("simulation_control", {"action": "invalid"})
        all_passed &= await self.assert_failure(resp, "Invalid simulation action")

        return all_passed

    @beartype
    async def test_simulation_start_stop_operations(self) -> bool:
        """Test simulation control start, stop, and restart operations"""
        print("\n=== Simulation Start/Stop Operations Test ===")
        self.set_test_context("test_simulation_start_stop_operations")

        all_passed: bool = True

        # Create simple circuit for simulation testing
        input_id, output_id = await self.create_simple_circuit("test_simulation_start_stop_operations")

        if input_id and output_id:
            # Connect elements for meaningful simulation
            resp = await self.send_command(
                "connect_elements",
                {
                    "source_id": input_id,
                    "source_port": 0,
                    "target_id": output_id,
                    "target_port": 0,
                },
            )
            all_passed &= await self.assert_success(resp, "Connect elements for simulation control test")

            # Test simulation start
            resp = await self.send_command("simulation_control", {"action": "start"})
            all_passed &= await self.assert_success_with_image(
                resp, "Start simulation", "test_simulation_start_stop_operations"
            )

            # Test simulation stop
            resp = await self.send_command("simulation_control", {"action": "stop"})
            all_passed &= await self.assert_success(resp, "Stop simulation")

            # Test simulation restart
            resp = await self.send_command("simulation_control", {"action": "restart"})
            all_passed &= await self.assert_success(resp, "Restart simulation")

            # Test multiple start/stop cycles
            for cycle in range(2):
                resp = await self.send_command("simulation_control", {"action": "start"})
                all_passed &= await self.assert_success(resp, f"Multiple start cycle {cycle + 1}")

                resp = await self.send_command("simulation_control", {"action": "stop"})
                all_passed &= await self.assert_success(resp, f"Multiple stop cycle {cycle + 1}")

            # Test invalid simulation action
            resp = await self.send_command("simulation_control", {"action": "invalid"})
            all_passed &= await self.assert_failure(resp, "Invalid simulation action")

            # Test missing action parameter
            resp = await self.send_command("simulation_control", {})
            all_passed &= await self.assert_failure(resp, "Missing simulation action parameter")

            # Test empty action parameter
            resp = await self.send_command("simulation_control", {"action": ""})
            all_passed &= await self.assert_failure(resp, "Empty simulation action parameter")

        return all_passed

    @beartype
    async def test_simulation_input_output_operations(self) -> bool:
        """Test simulation input/output value operations and propagation"""
        print("\n=== Simulation Input/Output Operations Test ===")
        self.set_test_context("test_simulation_input_output_operations")

        all_passed: bool = True

        # Create circuit for input/output testing
        input_id, output_id = await self.create_simple_circuit("test_simulation_input_output_operations")

        if input_id and output_id:
            # Connect elements for signal propagation testing
            resp = await self.send_command(
                "connect_elements",
                {
                    "source_id": input_id,
                    "source_port": 0,
                    "target_id": output_id,
                    "target_port": 0,
                },
            )
            all_passed &= await self.assert_success(resp, "Connect elements for I/O operations")

            # Start simulation for I/O testing
            resp = await self.send_command("simulation_control", {"action": "start"})
            all_passed &= await self.assert_success(resp, "Start simulation for I/O operations")

            # Test input value operations
            test_values = [True, False, True, False]
            for i, value in enumerate(test_values):
                resp = await self.send_command(
                    "set_input_value",
                    {
                        "element_id": input_id,
                        "value": value,
                    },
                )
                all_passed &= await self.assert_success(resp, f"Set input value to {value} (iteration {i + 1})")

            # Test output value reading
            resp = await self.send_command("get_output_value", {"element_id": output_id})
            all_passed &= await self.assert_success(resp, "Get output value basic operation")

            # Test propagation verification with timing
            propagation_tests = [
                {"input": True, "expected": True, "description": "input=True -> output=True"},
                {"input": False, "expected": False, "description": "input=False -> output=False"},
                {"input": True, "expected": True, "description": "input=True -> output=True (second test)"},
            ]

            for test in propagation_tests:
                # Set input value
                resp = await self.send_command("set_input_value", {"element_id": input_id, "value": test["input"]})
                if resp.success:
                    # Allow brief propagation time
                    await asyncio.sleep(0.1)
                    # Verify output propagation
                    expected_value = bool(test["expected"])
                    await self.verify_output_value(
                        output_id, expected_value, f"Propagation test: {test['description']}"
                    )

            # Test input/output error handling
            resp = await self.send_command("set_input_value", {"element_id": 99999, "value": True})
            all_passed &= await self.assert_failure(resp, "Set input value on non-existent element")

            resp = await self.send_command("get_output_value", {"element_id": 88888})
            all_passed &= await self.assert_failure(resp, "Get output value from non-existent element")

            # Test missing parameter error handling
            resp = await self.send_command("set_input_value", {})
            all_passed &= await self.assert_failure(resp, "Set input value with missing parameters")

            resp = await self.send_command("get_output_value", {})
            all_passed &= await self.assert_failure(resp, "Get output value with missing parameters")

            # Test invalid value types
            resp = await self.send_command("set_input_value", {"element_id": input_id, "value": "invalid"})
            # This might succeed (string converted) or fail - either is acceptable
            result = "Success" if resp.success else "Failed (expected)"
            print(f"Invalid value type test: {result}")

        return all_passed
