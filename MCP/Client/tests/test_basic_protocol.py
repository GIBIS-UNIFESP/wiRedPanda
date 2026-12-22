#!/usr/bin/env python3
"""
Basic Protocol Tests

Tests for fundamental MCP protocol functionality including:
- Protocol workflow and integration
- Communication patterns
- JSON validation
- Error handling

Tests for basic MCP protocol functionality
"""

import asyncio
import contextlib
import json
import sys
from collections.abc import Awaitable, Callable

from beartype import beartype

from mcp_client.mcp_infrastructure import MCPInfrastructure, read_line

# Import models - needed for test_invalid_json_handling
from mcp_client.mcp_models import MCPResponse

# Import base infrastructure
from tests.mcp_test_base import MCPTestBase


class BasicProtocolTests(MCPTestBase):
    """Tests for basic MCP protocol functionality"""

    CATEGORY_NAME = "BASIC PROTOCOL"

    def tests(self) -> list[Callable[[], Awaitable[bool]]]:
        return [
            self.test_basic_protocol,
            self.test_protocol_communication,
            self.test_error_handling,
            self.test_invalid_json_handling,
            self.test_response_longer_than_the_stream_limit,
            self.test_stderr_line_longer_than_the_stream_limit,
        ]

    # ==================== TEST METHODS ====================
    # Test method implementations

    @beartype
    async def test_basic_protocol(self) -> bool:
        """Basic protocol workflow and integration"""
        print("\n=== Basic Protocol Test ===")

        all_passed = True

        # Test basic protocol workflow: command -> verification

        # Test command chaining
        resp = await self.send_command("list_elements", {})
        all_passed &= await self.assert_success(resp, "Protocol workflow: list empty circuit")
        if resp.success:
            result = await self.get_response_result(resp)
            if result and "elements" in result:
                if len(result["elements"]) == 0:
                    self.infrastructure.output.success("✅ Protocol workflow: empty circuit confirmed")
                else:
                    print("❌ Protocol workflow: expected empty circuit")
                    all_passed = False
            else:
                print("❌ Protocol workflow: invalid list_elements response")
                all_passed = False

        # Test protocol response structure consistency
        commands_to_test = ["new_circuit", "list_elements", "simulation_control"]
        for cmd in commands_to_test:
            if cmd == "simulation_control":
                resp = await self.send_command(cmd, {"action": "stop"})
            else:
                resp = await self.send_command(cmd, {})

            # Verify all responses have consistent structure
            if hasattr(resp, "success") and hasattr(resp, "result"):
                self.infrastructure.output.success(f"✅ Protocol consistency: {cmd} structure valid")
            else:
                print(f"❌ Protocol consistency: {cmd} structure invalid")
                all_passed = False

        return all_passed

    @beartype
    async def test_protocol_communication(self) -> bool:
        """Test basic MCP protocol communication functionality"""
        print("\n=== Protocol Communication Test ===")

        all_passed = True

        # Test unknown command handling
        resp = await self.send_command("unknown_command", {})
        all_passed &= await self.assert_failure(resp, "Unknown command handling")

        # Test valid command with empty parameters
        resp = await self.send_command("list_elements", {})
        all_passed &= await self.assert_success(resp, "Valid command with empty parameters")

        return all_passed

    @beartype
    async def test_error_handling(self) -> bool:
        """Malformed JSON request handling"""
        print("\n=== Error Handling Test ===")

        all_passed = True

        # Test malformed JSON requests
        try:
            test_cases = [
                '{"jsonrpc": "2.0", "method": "", "params": {}, "id": 1}',  # empty method
                '{"jsonrpc": "2.0", "params": {}, "id": 1}',  # missing method
                '{"jsonrpc": "2.0", "method": "test", "id": 1}',  # missing params
            ]

            for test_case in test_cases:
                if not self.process or self.process.stdin is None or self.process.stdout is None:
                    raise RuntimeError("MCP process not available for malformed request test")

                # Write using async methods
                self.process.stdin.write((test_case + "\n").encode("utf-8"))
                await self.process.stdin.drain()

                # Read response with timeout using async methods
                try:
                    response_line_bytes = await asyncio.wait_for(read_line(self.process.stdout), timeout=5.0)
                    response_line = response_line_bytes.decode("utf-8").strip()
                except asyncio.TimeoutError:
                    response_line = ""

                if response_line:
                    resp = json.loads(response_line)
                    if not resp.get("success", False):
                        self.infrastructure.output.success(f"✅ Rejected malformed request: {test_case[:30]}...")
                    else:
                        print(f"❌ Accepted malformed request: {test_case[:30]}...")
                        all_passed = False
                else:
                    print(f"❌ Timeout on: {test_case[:30]}...")
                    all_passed = False
        except Exception as e:
            print(f"❌ Error handling test failed: {e}")
            all_passed = False

        return all_passed

    @beartype
    async def test_invalid_json_handling(self) -> bool:
        """Test invalid JSON parsing and error handling"""
        print("\n=== Invalid JSON Handling Test ===")

        all_passed = True

        # Test invalid JSON (manual test since we can't use send_command)
        try:
            if not self.process or self.process.stdin is None or self.process.stdout is None:
                raise RuntimeError("MCP process not available for invalid JSON test")

            # Write using async methods
            self.process.stdin.write(b"invalid json\n")
            await self.process.stdin.drain()

            # Read response with timeout using async methods
            try:
                response_line_bytes = await asyncio.wait_for(read_line(self.process.stdout), timeout=1.0)
                response_line = response_line_bytes.decode("utf-8").strip()
            except asyncio.TimeoutError:
                print("❌ No response to invalid JSON")
                return False

            if response_line:
                try:
                    raw_resp = json.loads(response_line)
                    resp = MCPResponse(**raw_resp)
                    all_passed &= await self.assert_failure(resp, "Invalid JSON handling")
                except json.JSONDecodeError:
                    # This is expected for invalid JSON input - the server might return an error message
                    print(f"❌ Invalid JSON test failed: '{response_line}'")
                    all_passed = False
            else:
                print("❌ No response to invalid JSON")
                all_passed = False

        except Exception as e:
            print(f"❌ Invalid JSON test failed: {e}")
            all_passed = False

        # Test completed successfully if we got here
        if all_passed:
            self.infrastructure.output.success("✅ Invalid JSON handling test completed")

        return all_passed

    @beartype
    async def test_response_longer_than_the_stream_limit(self) -> bool:
        """A response longer than asyncio's 64 KiB line limit is read whole, and the next command gets its own"""
        print("\n=== Response Longer Than The Stream Limit Test ===")

        resp = await self.send_command("new_circuit", {})
        if not await self.assert_success(resp, "Long response: new circuit"):
            return False
        for i in range(700):
            if await self.create_element_checked("And", 80 * (i % 35), 80 * (i // 35), "Long response: create") is None:
                return False

        resp = await self.send_command("list_elements", {})
        result = await self.assert_success_and_get_result(resp, "Long response: list 700 elements")
        if result is None:
            return False
        if len(result.get("elements", [])) != 700:
            self.report_failure(f"Long response: listed {len(result.get('elements', []))} elements, not 700")
            return False
        # The server sends the compact form, so the measure is the compact one; it is a lower bound on the wire line
        if len(json.dumps(result, separators=(",", ":"))) <= 64 * 1024:
            self.report_failure("Long response: the listing is not longer than 64 KiB, so it tests nothing")
            return False

        resp = await self.send_command("get_tab_count", {})
        result = await self.assert_success_and_get_result(resp, "Long response: the next command")
        if result is None or "elements" in result:
            self.report_failure("Long response: the next command did not get its own response")
            return False

        self.infrastructure.output.success("✅ Long response read whole, the next command in step")
        return await self.cleanup_circuit("Long response")

    @beartype
    async def test_stderr_line_longer_than_the_stream_limit(self) -> bool:
        """The stderr drain reads past a line longer than asyncio's 64 KiB limit, so the server never blocks on it"""
        print("\n=== Stderr Line Longer Than The Stream Limit Test ===")

        # The child writes a line past the limit, then far more than the pipe and the reader's buffer hold: it reaches
        # its answer on stdout only if the drain is still reading
        child_source = (
            "import sys\n"
            "sys.stderr.write('x' * 100000 + '\\n')\n"
            "sys.stderr.write(('y' * 99 + '\\n') * 20000)\n"
            "sys.stderr.flush()\n"
            "print('ANSWER', flush=True)\n"
        )
        child = await asyncio.create_subprocess_exec(
            sys.executable,
            "-c",
            child_source,
            stdin=asyncio.subprocess.DEVNULL,
            stdout=asyncio.subprocess.PIPE,
            stderr=asyncio.subprocess.PIPE,
        )
        drain_owner = MCPInfrastructure(enable_validation=False)
        drain_owner.process = child
        # The test drives the drain the client starts, so it calls that method itself
        drain = asyncio.create_task(drain_owner._drain_stderr())  # pylint: disable=protected-access
        answer = b""
        try:
            if child.stdout is not None:
                answer = await asyncio.wait_for(read_line(child.stdout), timeout=10.0)
        except asyncio.TimeoutError:
            pass
        finally:
            if child.returncode is None:
                with contextlib.suppress(ProcessLookupError):
                    child.kill()
            drain.cancel()
            await asyncio.wait([drain])
            # Reads what a stopped drain left: wait() alone never returns while the reader holds the pipe paused
            await child.communicate()

        if answer.strip() != b"ANSWER":
            self.report_failure("Stderr drain: the child blocked on stderr after a line longer than the stream limit")
            return False

        self.infrastructure.output.success("✅ Stderr drain read past a line longer than the stream limit")
        return True
