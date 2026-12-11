#!/usr/bin/env python3
"""
MCPValidation: Response validation and assertion helpers for MCP testing

This module provides validation methods for MCP (Model Context Protocol)
testing including response validation, element verification, and assertion helpers.
"""

from typing import TYPE_CHECKING, Any, cast

from beartype import beartype
from pydantic import ValidationError

from protocol import OutputStatus, OutputValueResult, expected_status

# Import for runtime use
from .mcp_infrastructure import MCPInfrastructure

# Import pydantic models
from .mcp_models import MCPResponse, TestResults
from .mcp_organizer import MCPTestOrganizer

if TYPE_CHECKING:
    pass  # All imports now done at runtime


class MCPValidation:
    """Validation methods: Response validation, element verification, assertion helpers"""

    def __init__(
        self, test_results: TestResults, infrastructure: MCPInfrastructure, organizer: MCPTestOrganizer | None = None
    ) -> None:
        self.test_results = test_results
        self.infrastructure = infrastructure
        self.organizer = organizer

    @beartype
    async def assert_success(self, response: MCPResponse, test_name: str) -> bool:
        """Assert command was successful with proper response validation"""
        # Response is already validated by pydantic MCPResponse model
        if not response.success:
            error = response.error or "Unknown error"
            self.test_results.errors.append(f"{test_name}: {error}")
            print(f"❌ {test_name}: {error}")
            return False

        self.infrastructure.output.success(f"✅ {test_name}")
        return True

    @staticmethod
    @beartype
    async def get_response_result(response: MCPResponse) -> dict[str, Any] | None:
        """Get the result data from a successful response"""
        return response.result if response.success else None

    async def assert_success_with_image(self, response: MCPResponse, test_name: str, test_context: str = "") -> bool:
        """Assert command was successful and export circuit image"""
        success = await self.assert_success(response, test_name)
        if success and self.organizer and self.organizer.export_images:
            # Export circuit image after successful operation
            image_name = f"{test_context}_{test_name}" if test_context else test_name
            print(f"   🖼️  Capturing circuit state: {image_name}")
            await self.organizer.export_circuit_image(image_name, self.infrastructure)
        return success

    @beartype
    async def assert_failure(self, response: MCPResponse, test_name: str) -> bool:
        """Assert command was expected to fail"""
        if response.success:
            self.test_results.errors.append(f"{test_name}: Expected failure but got success")
            print(f"❌ {test_name}: Expected failure but got success")
            return False

        self.infrastructure.output.success(f"✅ {test_name} (expected failure)")
        return True

    @beartype
    async def validate_element_id(self, element_id: Any, test_name: str) -> bool:
        """Validate element ID is a positive integer"""
        if not isinstance(element_id, int) or element_id <= 0:
            print(f"❌ {test_name}: Invalid element_id: {element_id}")
            self.test_results.errors.append(f"{test_name}: Invalid element_id: {element_id}")
            return False
        return True

    @beartype
    async def validate_element_creation_response(self, response: MCPResponse, test_name: str) -> int | None:
        """Validate element creation response and return element_id (or None if validation fails)"""
        if not await self.assert_success(response, test_name):
            return None

        result = await self.get_response_result(response)
        if not result or "element_id" not in result:
            print(f"❌ {test_name}: Missing element_id in response")
            self.test_results.errors.append(f"{test_name}: Missing element_id")
            return None

        element_id = result["element_id"]
        if await self.validate_element_id(element_id, f"{test_name} ID validation"):
            return cast(int, element_id)
        return None

    @beartype
    async def verify_connection_exists(self, source_id: int, target_id: int, test_name: str) -> bool:
        """Verify a connection exists between two elements"""
        try:
            resp = await self.infrastructure.send_command("list_connections", {})
            if not await self.assert_success(resp, f"{test_name} - list connections"):
                return False

            result = await self.get_response_result(resp)
            if not result or "connections" not in result:
                return False

            # Look for the actual connection
            connections = result["connections"]
            for conn in connections:
                if conn.get("source_id") == source_id and conn.get("target_id") == target_id:
                    self.infrastructure.output.success(
                        f"✅ {test_name}: Connection verified ({source_id} -> {target_id})"
                    )
                    return True

            print(f"❌ {test_name}: Connection not found ({source_id} -> {target_id})")
            return False

        except (ValueError, KeyError, AttributeError, TypeError) as e:
            print(f"❌ {test_name}: Connection verification failed: {e}")
            return False

    @beartype
    async def read_output_status(self, element_id: int, test_name: str, port: int = 0) -> OutputStatus | None:
        """The four-state status of an element's port, or None, with the failure recorded, when the read fails"""
        params: dict[str, Any] = {"element_id": element_id}
        if port:
            params["port"] = port
        resp = await self.infrastructure.send_command("get_output_value", params)
        if not await self.assert_success(resp, f"{test_name} - get output value"):
            return None
        try:
            return OutputValueResult.model_validate(resp.result).status
        except ValidationError as e:
            print(f"❌ {test_name}: Output value result malformed: {e}")
            self.test_results.errors.append(f"{test_name}: Output value result malformed - {e}")
            return None

    @beartype
    async def verify_output_value(self, element_id: int, expected: bool | str, test_name: str) -> bool:
        """Verify an output's status: a bool expects that level, a string names a status (`unknown`, `error`)"""
        expected_name = expected_status(expected)
        actual = await self.read_output_status(element_id, test_name)
        if actual is None:
            return False
        if actual == expected_name:
            self.infrastructure.output.success(f"✅ {test_name}: Output status correct ({actual})")
            return True

        print(f"❌ {test_name}: Expected {expected_name}, got {actual}")
        self.test_results.errors.append(f"{test_name}: Status mismatch - expected {expected_name}, got {actual}")
        return False
