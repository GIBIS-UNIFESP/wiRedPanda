#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""
Run all IC generator scripts in dependency order (topologically sorted).

This script executes all IC generator scripts in an order that respects
inter-generator dependencies, ensuring that each generator's required
components are available before it runs.

Usage:
    python3 run_all_generators.py [--verbose] [--jobs N]
    python3 run_all_generators.py --check     # are the saved components up to date?

Level Structure:
- Level 1: Storage & Latching (4 generators)
- Level 2: Simple Arithmetic & Logic (13 generators)
- Level 3: Enhanced Logic & 1-bit Systems (5 generators)
- Level 4: 4-bit Arithmetic & Systems (13 generators)
- Level 5: 4-bit Control & Advanced (11 generators)
- Level 6: 8-bit Arithmetic & Storage (8 generators)
- Level 7: CPU Building Blocks (8 generators)
- Level 8: Pipeline Stages (4 generators)
- Level 9: Complete CPUs (6 generators)
"""

import ast
import asyncio
import collections
import os
import re
import shutil
import signal
import subprocess
import sys
import tempfile
from collections import Counter
from datetime import datetime
from pathlib import Path


def discover_generators(generators_dir: Path) -> list[str]:
    """Dynamically discover all generator scripts matching create_*.py pattern"""
    pattern = "create_*.py"
    generators = sorted([f.name for f in generators_dir.glob(pattern)])
    return generators


def extract_component_names(script_path: Path) -> list[str]:
    """Extract all output component names from a generator script.

    Reads the output_file assignment from the script, or derives the name from
    the script's own file name when the path is built elsewhere (the generators
    that only configure a shared builder).

    Returns a list of component names (without .panda extension).
    """
    try:
        content = script_path.read_text(encoding="utf-8")

        # Look for literal string: output_file = ... / "component.panda"
        match = re.search(r'output_file\s*=\s*(?:str\()?\s*[^"]*?[/\\]\s*["\']([^"\']+)\.panda["\']', content)
        if match:
            return [match.group(1)]

        # Look for simple string without .panda extension
        match = re.search(r'output_file\s*=\s*str\([^)]*[/\\]\s*["\']([^"\']+)["\']', content)
        if match:
            return [match.group(1)]

        # Fallback to script name
        match = re.match(r"create_(.+?)\.py$", script_path.name)
        return [match.group(1)] if match else []
    except OSError as e:
        print(f"⚠️  Could not read {script_path.name}: {e}")
        match = re.match(r"create_(.+?)\.py$", script_path.name)
        return [match.group(1)] if match else []


def extract_dependencies(script_path: Path) -> set[str]:
    """Extract IC component dependencies from a generator script.

    Dependencies are always written as plain string literals naming another
    component, e.g. ``instantiate_ic(str(IC_COMPONENTS_DIR / "level2_full_adder_1bit"))``.
    We parse the script with ``ast`` and scan only *value* string literals,
    skipping docstrings (a bare string-expression statement) and ignoring
    comments for free. This is why we don't strip text by hand: a single-line
    docstring opens and closes a triple-quoted string on one line, which
    defeats naive line-by-line toggling — that would flip the "inside a string"
    state and silently drop every dependency in the rest of the file.

    The script's own output components are excluded.
    """
    dependencies: set[str] = set()
    output_components = set(extract_component_names(script_path))
    component_pattern = re.compile(r"level\d+_[a-z0-9_]+")

    try:
        content = script_path.read_text(encoding="utf-8")
    except OSError as e:
        print(f"⚠️  Could not read {script_path.name}: {e}")
        return dependencies

    try:
        tree = ast.parse(content, filename=str(script_path))
    except SyntaxError as e:
        print(f"⚠️  Could not parse {script_path.name}: {e}")
        return dependencies

    # Collect docstring nodes (the first statement of a module/class/function
    # when it is a bare string literal) so prose like "Level 9: Complete CPUs"
    # is never mistaken for a dependency.
    docstring_nodes = set()
    for node in ast.walk(tree):
        if isinstance(node, (ast.Module, ast.ClassDef, ast.FunctionDef, ast.AsyncFunctionDef)):
            first = node.body[0] if node.body else None
            if (
                isinstance(first, ast.Expr)
                and isinstance(first.value, ast.Constant)
                and isinstance(first.value.value, str)
            ):
                docstring_nodes.add(first.value)

    for node in ast.walk(tree):
        if isinstance(node, ast.Constant) and isinstance(node.value, str) and node not in docstring_nodes:
            for match in component_pattern.findall(node.value):
                if match not in output_components:
                    dependencies.add(match)

    return dependencies


def build_dependency_graph(
    generators_dir: Path, generator_scripts: list[str]
) -> tuple[dict[str, set[str]], dict[str, str]]:
    """Build a dependency graph of generators.

    Returns:
    - Dict mapping generator script name to set of components it depends on
    - Dict mapping component name to generator script that produces it
    """
    dep_graph = {}
    component_to_gen = {}

    for script in generator_scripts:
        script_path = generators_dir / script
        deps = extract_dependencies(script_path)
        dep_graph[script] = deps

        # Track which generator produces which component(s)
        for component in extract_component_names(script_path):
            component_to_gen[component] = script

    return dep_graph, component_to_gen


def topological_sort(
    generators: list[str], dependency_graph: dict[str, set[str]], component_to_gen: dict[str, str]
) -> list[str]:
    """Topologically sort generators based on dependencies.

    Uses Kahn's algorithm to produce a valid execution order.
    Returns generators in dependency order (dependencies first).

    Args:
        generators: List of generator script names
        dependency_graph: Maps generator -> components it depends on
        component_to_gen: Maps component name -> generator that produces it

    Raises:
        RuntimeError: If a dependency cycle is detected or missing dependencies are found
    """
    # Build generator dependency graph (script to script)
    gen_graph: dict[str, set[str]] = {}
    in_degree: dict[str, int] = {}

    for gen in generators:
        gen_graph[gen] = set()
        in_degree[gen] = 0

    # Build edges: if generator A depends on component from B, add edge B -> A
    # Track edges as a set to avoid inflating in_degree when a generator
    # depends on multiple outputs from the same producer (e.g. register_file
    # depends on decoder_2to4, decoder_3to8, decoder_4to16 all from decoder_nbit)
    seen_edges: set[tuple[str, str]] = set()
    missing_deps: dict[str, set[str]] = {}

    for gen in generators:
        for component_dep in dependency_graph[gen]:
            if component_dep in component_to_gen:
                producer = component_to_gen[component_dep]
                if producer != gen and producer in gen_graph:
                    edge = (producer, gen)
                    if edge not in seen_edges:
                        seen_edges.add(edge)
                        gen_graph[producer].add(gen)
                        in_degree[gen] += 1
            else:
                # Track missing dependencies for reporting
                if gen not in missing_deps:
                    missing_deps[gen] = set()
                missing_deps[gen].add(component_dep)

    # Report missing dependencies
    if missing_deps:
        print("⚠️  Missing dependencies detected:")
        for gen in sorted(missing_deps.keys()):
            missing_list = ", ".join(sorted(missing_deps[gen]))
            print(f"   • {gen} depends on: {missing_list}")
        raise RuntimeError(f"Cannot proceed: {len(missing_deps)} generator(s) have unmet dependencies")

    # Kahn's algorithm with deque for O(n) queue operations instead of O(n²)
    queue = collections.deque([gen for gen in generators if in_degree[gen] == 0])
    sorted_order = []

    while queue:
        current = queue.popleft()
        sorted_order.append(current)

        for neighbor in gen_graph[current]:
            in_degree[neighbor] -= 1
            if in_degree[neighbor] == 0:
                queue.append(neighbor)

    # Check for cycles
    if len(sorted_order) != len(generators):
        cyclic = sorted(set(generators) - set(sorted_order))
        error_msg = f"Dependency cycle detected among {len(cyclic)} generator(s): {', '.join(cyclic)}"
        print(f"❌ {error_msg}")
        raise RuntimeError(error_msg)

    return sorted_order


def failure_reason(stdout: str, stderr: str) -> str:
    """Summarise why a generator failed.

    Generators report their own errors on stdout as lines starting with a cross
    mark (ICBuilderBase.log_error), and uncaught exceptions go to stderr, so
    both streams have to be looked at.
    """
    reported = [line.strip() for line in stdout.splitlines() if line.strip().startswith(("❌", "Error:"))]
    crashed = [line.strip() for line in stderr.splitlines() if line.strip()][-3:]
    return " | ".join(reported + crashed) or "no error output"


async def outdated_components(saved_dir: Path, generated_dir: Path) -> list[str]:
    """Return the names of the components whose circuit is not the same in both folders.

    Files with the same bytes are the same circuit. The others are loaded to
    compare their elements, positions and connections, because a new application
    version can write the same circuit differently.
    """
    sys.path.insert(0, str(Path(__file__).resolve().parents[4] / "MCP" / "Client"))
    from mcp_client.mcp_infrastructure import MCPInfrastructure

    saved = {path.name: path for path in saved_dir.glob("*.panda")}
    generated = {path.name: path for path in generated_dir.glob("*.panda")}
    outdated = sorted(saved.keys() ^ generated.keys())
    changed = [
        name
        for name in sorted(saved.keys() & generated.keys())
        if saved[name].read_bytes() != generated[name].read_bytes()
    ]
    if not changed:
        return outdated

    mcp = MCPInfrastructure(enable_validation=False)

    async def call(command: str, **parameters: str) -> dict:
        response = await mcp.send_command(command, parameters, timeout=120.0)
        if not response.success or response.result is None:
            raise RuntimeError(f"{command} failed: {response.message}")
        return response.result

    async def circuit(path: Path) -> tuple[Counter, Counter]:
        await call("load_circuit", filename=str(path))
        elements = {
            e["element_id"]: (e["type"], e["label"], e["input_size"], e["output_size"], round(e["x"]), round(e["y"]))
            for e in (await call("list_elements"))["elements"]
        }
        connections = (await call("list_connections"))["connections"]
        await call("close_circuit")
        return Counter(elements.values()), Counter(
            (elements[c["source_id"]], c["source_port"], elements[c["target_id"]], c["target_port"])
            for c in connections
        )

    if not await mcp.start_mcp():
        raise RuntimeError("Could not start wiRedPanda to compare the components")
    try:
        for name in changed:
            if await circuit(saved[name]) != await circuit(generated[name]):
                outdated.append(name)
    finally:
        await mcp.stop_mcp()
    return sorted(outdated)


def run_with_children(command: list[str], timeout: int, **options) -> subprocess.CompletedProcess[str]:
    """subprocess.run() that on a timeout also ends what the command started.

    A generator starts wiRedPanda; killing only the script would leave it running.
    """
    with subprocess.Popen(
        command, stdout=subprocess.PIPE, stderr=subprocess.PIPE, start_new_session=sys.platform != "win32", **options
    ) as process:
        try:
            stdout, stderr = process.communicate(timeout=timeout)
        except subprocess.TimeoutExpired:
            if sys.platform == "win32":
                subprocess.run(["taskkill", "/T", "/F", "/PID", str(process.pid)], capture_output=True, check=False)
            else:
                os.killpg(process.pid, signal.SIGKILL)
            raise
    return subprocess.CompletedProcess(command, process.returncode, stdout, stderr)


class GeneratorRunner:
    """Runs all IC generators and collects results"""

    def __init__(self, verbose: bool = False, timeout: int = 120, jobs: int = 1):
        self.verbose = verbose
        self.timeout = timeout
        self.jobs = jobs
        self.generators_dir = Path(__file__).parent
        self.results: dict[str, tuple[bool, str]] = {}
        self.start_time = None
        self.end_time = None
        self.dependency_graph: dict[str, set[str]] = {}
        self.component_to_gen: dict[str, str] = {}

    async def run_generator(self, script_name: str) -> tuple[bool, str]:
        """Run a single generator script"""
        script_path = self.generators_dir / script_name

        if not script_path.exists():
            return False, f"Script not found: {script_path}"

        try:
            # Build subprocess environment with MCP/Client on PYTHONPATH so
            # generator scripts can import mcp_infrastructure without sys.path hacks.
            mcp_client = str(self.generators_dir.parent.parent.parent.parent / "MCP" / "Client")
            env = os.environ.copy()
            env["PYTHONPATH"] = os.pathsep.join(filter(None, [mcp_client, env.get("PYTHONPATH", "")]))

            # Run the generator script
            result = await asyncio.to_thread(
                run_with_children,
                [sys.executable, str(script_path)],
                timeout=self.timeout,
                cwd=str(self.generators_dir),
                # Generators write UTF-8 whatever the system code page is
                # (mcp_infrastructure reconfigures their stdout).
                encoding="utf-8",
                errors="replace",
                env=env,
            )

            if result.returncode == 0:
                return True, "Success"
            return False, f"Exit code {result.returncode}: {failure_reason(result.stdout, result.stderr)}"

        except subprocess.TimeoutExpired:
            return False, f"Timeout ({self.timeout}s)"
        except Exception as e:
            return False, str(e)

    async def run_all(self, generators: list[str]) -> dict[str, tuple[bool, str]]:
        """Run all generators in dependency order"""
        self.start_time = datetime.now()

        # Build dependency graph and sort generators
        self.dependency_graph, self.component_to_gen = build_dependency_graph(self.generators_dir, generators)
        sorted_generators = topological_sort(generators, self.dependency_graph, self.component_to_gen)

        print(f"🚀 Running {len(generators)} IC generators...")
        print(f"   Start time: {self.start_time.strftime('%Y-%m-%d %H:%M:%S')}")
        print("   Execution order: Dependency-based (topologically sorted)")
        print()

        slots = asyncio.Semaphore(self.jobs)
        tasks: dict[str, asyncio.Task[None]] = {}

        async def run_after_dependencies(script: str) -> None:
            dependencies = self.dependency_graph[script]
            await asyncio.gather(*(tasks[self.component_to_gen[dep]] for dep in dependencies))

            # A generator embeds its dependencies' .panda files, so running it after
            # one of them failed would silently build on a stale copy. Skipped
            # generators count as failed, which propagates down the chain.
            failed_deps = sorted(dep for dep in dependencies if not self.results[self.component_to_gen[dep]][0])
            if failed_deps:
                success, message = False, f"Skipped: failed dependencies: {', '.join(failed_deps)}"
            else:
                async with slots:
                    success, message = await self.run_generator(script)
            self.results[script] = (success, message)
            print(f"[{len(self.results):2d}/{len(generators)}] {'✅' if success else '❌'} {script}", end="")
            print("" if success else f": {message}", flush=True)

        # Dependencies come first in this order, so their tasks already exist
        for script in sorted_generators:
            tasks[script] = asyncio.create_task(run_after_dependencies(script))
        await asyncio.gather(*tasks.values())

        self.end_time = datetime.now()
        return self.results

    def print_summary(self):
        """Print summary of results"""
        print("\n" + "=" * 80)
        print("RESULTS SUMMARY")
        print("=" * 80)

        success_count = sum(1 for success, _ in self.results.values() if success)
        failure_count = len(self.results) - success_count
        total = len(self.results)

        # Summary statistics
        print("\n📊 Statistics:")
        print(f"   Total Generators:  {total}")
        print(f"   ✅ Successful:     {success_count}")
        print(f"   ❌ Failed:         {failure_count}")
        print(f"   Success Rate:      {success_count / total * 100:.1f}%")

        if self.start_time and self.end_time:
            duration = (self.end_time - self.start_time).total_seconds()
            print(f"   Duration:          {duration:.1f}s")
            if total > 0:
                print(f"   Avg per Generator: {duration / total:.1f}s")

        # Failed generators
        if failure_count > 0:
            print(f"\n❌ Failed Generators ({failure_count}):")
            for script, (success, message) in sorted(self.results.items()):
                if not success:
                    print(f"   • {script}")
                    print(f"     → {message}")

        # Successful generators
        if success_count > 0 and self.verbose:
            print(f"\n✅ Successful Generators ({success_count}):")
            for script, (success, _message) in sorted(self.results.items()):
                if success:
                    print(f"   • {script}")

        print("\n" + "=" * 80)

        # Exit code
        if failure_count == 0:
            print("✨ All generators completed successfully!")
            return 0
        print(f"⚠️  {failure_count} generator(s) failed. See details above.")
        return 1

    async def verify_output_files(self) -> bool:
        """Verify that every generator's .panda file exists and that all of them are valid"""
        print("\n🔍 Verifying output IC component files...")

        components_dir = self.generators_dir.parent / "Components"
        panda_files = list(components_dir.glob("*.panda")) if components_dir.exists() else []

        print(f"   Found {len(panda_files)} .panda files in {components_dir.name}/")

        present = {panda_file.stem for panda_file in panda_files}
        invalid = [(f"{name}.panda", "missing") for name in sorted(set(self.component_to_gen) - present)]
        for panda_file in sorted(panda_files):
            size = panda_file.stat().st_size
            if size == 0:
                invalid.append((panda_file.name, "empty file"))
                continue
            with panda_file.open("rb") as f:
                magic = f.read(4)
            if magic != b"WPCF":
                invalid.append((panda_file.name, f"invalid header: {magic!r}"))

        if invalid:
            print(f"   ⚠️  {len(invalid)} invalid file(s):")
            for name, reason in invalid:
                print(f"     • {name}: {reason}")
        else:
            print(f"   ✅ All {len(panda_files)} files are valid")

        # List some files
        if panda_files:
            print("   Sample files:")
            for panda_file in sorted(panda_files)[:5]:
                size_kb = panda_file.stat().st_size / 1024
                print(f"     • {panda_file.name} ({size_kb:.1f} KB)")
            if len(panda_files) > 5:
                print(f"     ... and {len(panda_files) - 5} more")

        return not invalid


async def main():
    """Main entry point"""
    import argparse

    # A redirected stdout uses the system code page on Windows, which usually
    # cannot represent the status symbols printed below.
    if sys.platform == "win32" and hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8")

    parser = argparse.ArgumentParser(description="Run all IC generator scripts")
    parser.add_argument("--verbose", "-v", action="store_true", help="Verbose output")
    parser.add_argument(
        "--timeout", "-t", type=int, default=120, help="Timeout in seconds per generator (default: 120)"
    )
    parser.add_argument("--jobs", "-j", type=int, default=1, help="Generators to run at the same time (default: 1)")
    parser.add_argument(
        "--check",
        action="store_true",
        help="Fail if a saved component differs from what its generator makes; saves nothing",
    )
    args = parser.parse_args()

    runner = GeneratorRunner(verbose=args.verbose, timeout=args.timeout, jobs=max(1, args.jobs))
    components_dir = runner.generators_dir.parent / "Components"
    saved_dir = Path(tempfile.mkdtemp(prefix="wiredpanda-components-")) if args.check else None

    try:
        if saved_dir:
            shutil.copytree(components_dir, saved_dir, dirs_exist_ok=True)

        # Discover generators dynamically
        generators = discover_generators(runner.generators_dir)
        if not generators:
            print(f"❌ No generator scripts found matching 'create_*.py' pattern in {runner.generators_dir}")
            return 1

        # Run all generators
        await runner.run_all(generators)

        # Verify output files
        files_valid = await runner.verify_output_files()

        # Print summary and return exit code
        exit_code = runner.print_summary()
        if not files_valid:
            print("⚠️  Some component files are missing or invalid. See the verification above.")
            return 1
        if saved_dir and exit_code == 0:
            outdated = await outdated_components(saved_dir, components_dir)
            if outdated:
                print(f"❌ {len(outdated)} saved component(s) differ from their generator: {', '.join(outdated)}")
                print("   Run run_all_generators.py and commit the result.")
                return 1
            print("✅ The saved components are up to date")
        return exit_code

    except KeyboardInterrupt:
        print("\n⏹️  Interrupted by user")
        return 1
    except RuntimeError as e:
        print(f"\n❌ Error: {e}")
        return 1
    except Exception as e:
        print(f"\n❌ Unexpected error: {e}")
        return 1
    finally:
        if saved_dir:
            for path in components_dir.glob("*.panda"):
                if not (saved_dir / path.name).exists():
                    path.unlink()
            shutil.copytree(saved_dir, components_dir, dirs_exist_ok=True)
            shutil.rmtree(saved_dir)


if __name__ == "__main__":
    exit_code = asyncio.run(main())
    sys.exit(exit_code)
