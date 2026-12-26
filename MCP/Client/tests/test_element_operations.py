#!/usr/bin/env python3
"""
Element Operations Tests

Tests for element management functionality including:
- Element creation and validation
- Element listing and enumeration
- Element deletion and cleanup
- Basic element workflow

MCP test implementation
"""

from collections.abc import Awaitable, Callable

from beartype import beartype

# Import base infrastructure
from tests.mcp_test_base import MCPTestBase


class ElementOperationTests(MCPTestBase):
    """Tests for element operations and management"""

    CATEGORY_NAME = "ELEMENT OPERATIONS"

    def tests(self) -> list[Callable[[], Awaitable[bool]]]:
        return [
            self.test_element_operations,
            self.test_element_creation,
            self.test_element_listing,
            self.test_element_ports,
            self.test_element_deletion,
            self.test_element_management_commands,
        ]

    # ==================== TEST METHODS ====================
    # Test method implementations

    @beartype
    async def test_element_operations(self) -> bool:
        """Basic element operations workflow"""
        print("\n=== Element Operations Test ===")
        self.set_test_context("test_element_operations")

        all_passed: bool = True

        # Create new circuit first
        # Test basic element workflow: create -> verify -> interact
        input_id = await self.create_element_checked(
            "InputButton", 100, 100, "Create workflow input element", label="WorkflowInput"
        )
        if input_id is None:
            all_passed = False
        output_id = await self.create_element_checked(
            "Led", 200, 100, "Create workflow output element", label="WorkflowOutput"
        )
        if output_id is None:
            all_passed = False

        # Test basic element interaction
        if input_id is not None:
            resp = await self.send_command("set_input_value", {"element_id": input_id, "value": True})
            all_passed &= await self.assert_success(resp, "Set input value in basic workflow")

        return all_passed

    @beartype
    async def test_element_creation(self) -> bool:
        """Test element creation with various types"""
        print("\n=== Element Creation Test ===")
        self.set_test_context("test_element_creation")

        all_passed: bool = True

        # Create new circuit first
        # Test valid element creation - known working types
        valid_element_types: list[str] = ["And", "Or", "Not", "InputButton", "Led"]
        created_elements: list[int | None] = []

        for i, elem_type in enumerate(valid_element_types):
            x, y = 100 + i * 150, 100
            element_id = await self.create_element_checked(
                elem_type, x, y, f"Create {elem_type} element", label=f"Test{elem_type}"
            )
            if element_id is not None:
                created_elements.append(element_id)
            else:
                all_passed = False

        # Test missing parameters instead
        resp = await self.send_command("create_element", {"type": "And"})  # Missing x, y
        all_passed &= await self.assert_failure(resp, "Missing required parameters rejection")

        return all_passed

    @beartype
    async def test_element_listing(self) -> bool:
        """Test element listing functionality"""
        print("\n=== Element Listing Test ===")
        self.set_test_context("test_element_listing")

        all_passed: bool = True

        # Create new circuit first
        # Create test elements for listing
        test_elements = ["InputButton", "And", "Or", "Led"]
        created_elements: list[int | None] = []

        for i, elem_type in enumerate(test_elements):
            x, y = 100 + i * 100, 100
            element_id = await self.create_element_checked(
                elem_type, x, y, f"Create {elem_type} for listing", label=f"List{elem_type}"
            )
            if element_id is not None:
                created_elements.append(element_id)
            else:
                all_passed = False

        # Test element listing
        resp = await self.send_command("list_elements", {})
        success = await self.assert_success_with_image(resp, "List elements", "test_element_listing")
        all_passed &= success
        if success:
            result = await self.get_response_result(resp)
            if result and "elements" in result:
                elements = result["elements"]
                expected_count = len([e for e in created_elements if e is not None])
                actual_count = len(elements)
                if actual_count == expected_count:
                    self.infrastructure.output.success(f"✅ Element count exact match: {actual_count}")
                    # Note: assert_success_with_image already incremented counters
                else:
                    print(f"❌ Element count mismatch: expected {expected_count}, got {actual_count}")
                    all_passed = False

        # Test empty circuit listing
        resp = await self.send_command("new_circuit", {})
        all_passed &= await self.assert_success(resp, "Create empty circuit for listing test")
        resp = await self.send_command("list_elements", {})
        success = await self.assert_success(resp, "List elements on empty circuit")
        all_passed &= success
        if success:
            result = await self.get_response_result(resp)
            if result and "elements" in result:
                elements = result["elements"]
                if len(elements) == 0:
                    self.infrastructure.output.success("✅ Empty circuit listing correct: 0 elements")
                    # Note: assert_success already incremented counters
                else:
                    print(f"❌ Empty circuit should have 0 elements, got {len(elements)}")
                    all_passed = False
                    # Note: This is additional validation, but assert_success already handled the counting

        return all_passed

    @beartype
    async def test_element_ports(self) -> bool:
        """Test that list_ports gives the names of the ports, and where they are"""
        print("\n=== Element Ports Test ===")
        self.set_test_context("test_element_ports")

        latch_id = await self.create_element_checked("DLatch", 100, 100, "Create latch to list its ports")
        if latch_id is None:
            return False

        resp = await self.send_command("list_ports", {"element_id": latch_id})
        result = await self.assert_success_and_get_result(resp, "List ports of a latch")
        if result is None:
            return False
        names = [[port["name"] for port in result[side]] for side in ("inputs", "outputs")]
        if names != [["Data", "Enable"], ["Q", "~Q"]]:
            print(f"❌ Wrong port names: {names}")
            return False
        if not all(port["x"] < output["x"] for port in result["inputs"] for output in result["outputs"]):
            print(f"❌ The inputs are not at the left of the outputs: {result}")
            return False

        resp = await self.send_command("list_ports", {"element_id": 999999})
        return await self.assert_failure(resp, "List ports of an element that does not exist")

    @beartype
    async def test_element_deletion(self) -> bool:
        """Test element deletion functionality and error handling"""
        print("\n=== Element Deletion Test ===")
        self.set_test_context("test_element_deletion")

        all_passed: bool = True

        # Create new circuit first
        # Create test elements for deletion
        test_elements = ["InputButton", "And", "Led"]
        created_elements: list[int | None] = []

        for i, elem_type in enumerate(test_elements):
            x, y = 100 + i * 100, 100
            element_id = await self.create_element_checked(
                elem_type, x, y, f"Create {elem_type} for deletion", label=f"Delete{elem_type}"
            )
            if element_id is not None:
                created_elements.append(element_id)
            else:
                all_passed = False

        # Test successful element deletion
        if created_elements and len(created_elements) >= 2:
            first_element = created_elements[0]
            second_element = created_elements[1]

            if first_element is not None:
                resp = await self.send_command("delete_element", {"element_id": first_element})
                all_passed &= await self.assert_success(resp, f"Delete element {first_element}")

                # Verify element was actually deleted by listing
                resp = await self.send_command("list_elements", {})
                success = await self.assert_success(resp, "List elements after deletion")
                all_passed &= success
                if success:
                    result = await self.get_response_result(resp)
                    if result and "elements" in result:
                        elements = result["elements"]
                        remaining_count = len(elements)
                        expected_remaining = len([e for e in created_elements if e is not None]) - 1
                        if remaining_count == expected_remaining:
                            self.infrastructure.output.success(
                                f"✅ Element deletion verified: {remaining_count} elements remaining"
                            )
                            # Note: assert_success already incremented counters
                        else:
                            print(
                                f"❌ Deletion verification failed: expected {expected_remaining}, got {remaining_count}"
                            )
                            all_passed = False

            # Test multiple deletions
            if second_element is not None:
                resp = await self.send_command("delete_element", {"element_id": second_element})
                all_passed &= await self.assert_success(resp, f"Delete element {second_element}")

        # Test delete non-existent element (error handling)
        resp = await self.send_command("delete_element", {"element_id": 99999})
        all_passed &= await self.assert_failure(resp, "Delete non-existent element")

        # Test delete with invalid parameters
        resp = await self.send_command("delete_element", {"element_id": -1})
        all_passed &= await self.assert_failure(resp, "Delete element with negative ID")

        # Test delete with missing parameters
        resp = await self.send_command("delete_element", {})
        all_passed &= await self.assert_failure(resp, "Delete element with missing ID parameter")

        return all_passed

    @beartype
    async def test_element_management_commands(self) -> bool:
        """Test element management commands: move_element, set_element_properties, disconnect_elements"""
        print("\n=== Element Management Commands Test ===")
        self.set_test_context("test_element_management_commands")

        all_passed: bool = True

        try:
            # Create elements for management testing
            elem1_id = await self.create_element_checked(
                "And", 100.0, 100.0, "create element for management", label="TestAnd1"
            )
            elem2_id = await self.create_element_checked(
                "Or", 200.0, 100.0, "create element for management", label="TestOr1"
            )

            # Early return if elements couldn't be created
            if not elem1_id or not elem2_id:
                print("❌ Failed to create elements for management testing")
                return False

            # Test move_element command
            move_resp = await self.send_command("move_element", {"element_id": elem1_id, "x": 150.0, "y": 150.0})
            if move_resp.success:
                self.infrastructure.output.success("✅ move_element succeeded")
                all_passed &= True
            else:
                print(f"❌ move_element failed: {move_resp.error}")
                all_passed = False

            # Test set_element_properties command (label only — port counts use dedicated commands)
            props_resp = await self.send_command(
                "set_element_properties", {"element_id": elem1_id, "label": "MovedAndGate"}
            )
            if props_resp.success:
                self.infrastructure.output.success("✅ set_element_properties succeeded")
                all_passed &= True
            else:
                print(f"❌ set_element_properties failed: {props_resp.error}")
                all_passed = False

            # Test change_input_size command
            size_resp = await self.send_command("change_input_size", {"element_id": elem1_id, "size": 3})
            if size_resp.success:
                self.infrastructure.output.success("✅ change_input_size succeeded")
                all_passed &= True
            else:
                print(f"❌ change_input_size failed: {size_resp.error}")
                all_passed = False

            # Create a connection for disconnect testing
            connect_resp = await self.send_command(
                "connect_elements", {"source_id": elem1_id, "source_port": 0, "target_id": elem2_id, "target_port": 0}
            )

            if not connect_resp.success:
                print(f"❌ Could not test disconnect - connection failed: {connect_resp.error}")
                all_passed = False

            # Test disconnect_elements command
            disconnect_resp = await self.send_command(
                "disconnect_elements", {"source_id": elem1_id, "target_id": elem2_id}
            )
            if disconnect_resp.success:
                self.infrastructure.output.success("✅ disconnect_elements succeeded")
                all_passed &= True
            else:
                print(f"❌ disconnect_elements failed: {disconnect_resp.error}")
                all_passed = False

        except Exception as e:
            print(f"❌ Element management test failed with exception: {e}")
            self.test_results.errors.append(f"test_element_management_commands: Exception - {e}")
            all_passed = False

        return all_passed
