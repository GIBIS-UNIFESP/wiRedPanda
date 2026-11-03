# Claude Memory - wiRedPanda Project

## Development Environment

### Build Tools

- **Build System**: CMake
- **CRITICAL**: Always build in `build/` directory to prevent accidental commits
- **Build Timeout**: Always use at least 5-10 minute timeout for compilation commands (2 minutes is insufficient)
- **ccache**: Compiler cache installed for faster builds - automatically used via PATH in devcontainer

### Build System Requirements

- **CMake Generator**: Ninja (required on all platforms for consistency)
- **Installation**:
  - Windows: `choco install ninja` or `scoop install ninja`
  - Linux: `apt install ninja-build` or `yum install ninja-build`
  - macOS: `brew install ninja`

### Build Commands (All Platforms)

```bash
# Configure with build type
cmake --preset debug
# Build
cmake --build --preset debug
# Tests
ctest --preset debug
```

- **mold linker**: Modern fast linker installed (`sudo apt install mold`) - automatically used by CMake when available
- **Visual Studio BuildTools**: `"C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"`

### Python Usage

- **CRITICAL**: On Unix systems (Linux/macOS), always use `python3` command instead of `python`
- The `python` command may not exist or point to Python 2.x on many Unix systems
- All Python scripts in this project require Python 3.x

### Development Features

Advanced development features supported:

**Coverage Analysis**:

- `cmake --preset coverage` (sets `--coverage` flags for GCC/Clang)

**Sanitizers**:

- Address Sanitizer: `cmake --preset asan`
- Thread Sanitizer: `cmake --preset tsan`
- Memory Sanitizer: `cmake --preset msan` (Clang only)
- UB Sanitizer: `cmake --preset ubsan`

**Windows Metadata**: Comprehensive application properties for professional deployment

### Testing

- Project uses Qt Test framework
- **IMPORTANT**: Always stay in project root directory - don't cd to build/
- **Test execution**: Use CMake presets for automatic configuration:

  ```bash
  ctest --preset debug
  ```

- **Individual test execution**: Run specific test classes directly:

  ```bash
  ./build/test_wiredpanda TestSceneUndoredo    # Run a specific test class
  ./build/test_wiredpanda TestFiles            # Run file loading tests
  ./build/test_wiredpanda -functions           # List all available test classes
  ```

- **CTest preset options**:
  - `ctest --preset debug` - Debug build tests
  - `ctest --preset release` - Release build tests
  - `ctest --preset coverage` - Coverage analysis
  - `ctest --preset asan` - Address Sanitizer
  - `ctest --preset tsan` - Thread Sanitizer
  - `ctest --preset msan` - Memory Sanitizer
  - `ctest --preset ubsan` - Undefined Behavior Sanitizer
  - Parallel execution and output on failure are automatic via CMakeLists.txt configuration

### Translations

- **CRITICAL**: Always use `cmake --build --preset debug --target update_translations` to refresh `.ts` files — never call `lupdate` directly or use any other target.
- This target passes `-tr-function-alias tr+=PANDACEPTION` so strings wrapped in the `PANDACEPTION()` macro are correctly extracted. Using any other invocation silently discards those strings.
- The translatable-strings golden reads `<preset build dir>/translatable_strings.ts`, which only the `translatable_strings_lupdate` target builds. A local run of the suite must build that target first; CI's Linux x86-64 Qt 6.9.3 job builds it before the suite.
- **Exercise/Tour content translations**: Exercise/Tour step text (`App/Resources/Exercises/*.json`, `App/Resources/Tours/*.json`) never passes through `tr()` — it's JSON, so `lupdate` can't see it. It goes through a *separate* Weblate "JSON file" component and a generated catalog, `App/Resources/Translations/ExerciseTour/en.json` (`Scripts/generate_exercise_tour_catalog.py`). Regenerating it is wired into the same `update_translations` target above — still one command. See "Exercise/Tour Content" below.

## Building and testing

What no single change owns: the pitfalls of building and testing this code base, and how to avoid each.

### Builds

- A debug build hides GCC's optimization-only diagnostics, so checks build the relwithdebinfo preset; CI builds release
  at `-O3 -Werror` with a strict GNU warning set (`-Wconversion`, `-Wold-style-cast`, `-Wuseless-cast`, `-Wshadow`,
  `-Wnull-dereference`, …). What GCC 15 at `-O2` raises, with the fix each needs:
  - `-Wnull-dereference` after `qgraphicsitem_cast` following a type test: cast in the condition,
    `if (auto *x = qgraphicsitem_cast<T *>(item))`; and on a conversion to a second base, which is null-checked: a
    comparator on the class's own type.
  - `-Wuseless-cast` on a cast of a `qsizetype` to itself; `-Wshadow` between a loop variable and an `if` initializer.
  - `-Werror=stringop-overflow` on `QVector<int>(count, -1)` when `count` may be negative: use `std::max(0, count)`.
    GCC reports it at the Qt header's line, so a pragma cannot target it.
  - `-Werror=sign-conversion` when casting `reserve()` sizes: cast to `std::size_t`.
- Unity builds put 8 sources in one translation unit, so names in anonymous namespaces and file-scope statics collide
  across neighbours: scan each batch, or put helpers in named namespaces. Adding a source shifts later batches, which
  can hide or reveal a missing include, and each target's precompiled header also supplies includes a source lacks.
  CI's Build workflow compiles each source alone on every C++ change, in its Ubuntu job without either ("(no
  unity/PCH)"), so a missing include fails there; the Sanitizers workflow's presets turn both off too, but it skips
  changes to `MCP/` and `Scripts/` alone. CI also builds with one large unity batch.
- GCC passes test code that clang rejects under `-Werror`: `QWARN` (`QTest::qWarn`, deprecated since Qt 6.3; GCC does
  not warn inside a system header's macro expansion), a `float` passed as a `qreal` argument (clang's
  `-Wdouble-promotion`), and a lambda init-capture named after the structured binding it copies (`[inputs = inputs]`,
  clang's `-Wshadow`). CI's macOS jobs build the tests with Apple clang; nothing checks clang locally, and ASan and
  UBSan are left to CI's Sanitizers workflow.
- CI's Ubuntu 24.04 GCC 13.3 raises `-Wrange-loop-construct` where GCC 13.4 and 15 do not: a structured binding that
  copies a small pair from an initializer list (`for (const auto [a, b] : {std::pair(...), ...})`) binds by reference.
  The `ubuntu:24.04` image's `g++` reproduces it.
- GCC 13 at `-O3`, CI's Ubuntu 24.04 release jobs, raises `-Wnull-dereference` where GCC 15 at `-O3` does not: a
  member call through a pointer a conditional may leave null (`element ? element->id() : other->id()`, the inlined
  `ItemWithId::id()`). A changed source's `-O3` compile is checked with `g++-13` too.
- MSVC's C4702 (unreachable code) comes from its code generator, which `/external:W0` does not reach, so Qt 6.12's
  overflow helpers raise it from Qt's own headers; the build disables it (`/wd4702`), as Microsoft documents for the
  back end's C47xx warnings.
- `<windows.h>` defines plain words as macros: `rpcndr.h` makes `small` a `char` and `hyper` an `__int64`, and
  `minwindef.h` makes `near` and `far` nothing. So an identifier with one of those names, in a file that includes it
  (`App/Main.cpp`, `MCP/Server/Core/MCPProcessor.cpp`, `Tests/Common/TestUtils.cpp`), fails MSVC's build ("'int'
  followed by 'char'", C2632) while GCC builds it.
- CI's Debian i386 job has a 32-bit `qsizetype`, so a `qint64` such as `QIODevice::pos()` passed where a `qsizetype` is
  taken narrows (`-Wconversion`), while a `static_cast<qsizetype>` is a useless cast on 64-bit Qt, where
  `qsizetype` is `qint64`: a value known to be small is cast to `int`.
  Its GCC at `-O3` also raises `-Wmaybe-uninitialized` on `QList<std::optional<T>>::value(i)`, which copies a
  disengaged `T()`: such an accessor returns `std::nullopt` itself for an index out of range.
- The libFuzzer build sees includes the GCC build hides, such as a header using `QPointF` and `QTransform` without
  including them.
- Build all targets before running the suite: the test target alone leaves out the one that copies the MCP schema, and
  twelve tests fail.
- Long runs (sweeps, oracles, timings) use an optimized build, one case per core, never a debug build.
- CI runs pylint over `Scripts/`, `Tests/Fixtures/` and the IC generators; the MCP client is checked with ruff, pyright
  and mypy, which are run before pushing a change to it. The lint workflow's steps are the full set: for the scripts
  job, ruff check and ruff format --check, pyrefly and vulture, besides pylint; for the MCP client, ruff format --check,
  pyrefly, vulture, pylint, deptry and import-linter, besides ruff, pyright and mypy. Run all of them before pushing.
- `Scripts/fix_style.py` runs over the C++ sources before every push: it orders the includes (the related header, then
  the standard library, then Qt and third parties, then the project's, each group sorted without regard to case),
  collapses runs of blank lines, and ends each file with one newline. It rewrites files in place and has no `--help`
  (an unknown option still runs it), so its changes are read before they are kept.

### Translatable strings

The translatable-strings golden compares `build/translatable_strings.ts`, which only its own target refreshes, so a
change that adds or removes `tr()` strings builds that target and updates the golden in the same commit; a build that
skips it compares a stale catalog and passes. A class that moves or is renamed keeps its strings' translation context,
or every language silently falls back to English. lupdate reads `PANDACEPTION()` as `tr()` but cannot read
`PANDACEPTION_WITH_CONTEXT()`, so that macro's message is marked at each site with `QT_TRANSLATE_NOOP()` in the same
context, or it never reaches the catalogs. The `.ts` catalogs themselves are refreshed at release, not mid-branch.

### Exception sites

Every `throw`, `PANDACEPTION`, `catch` and `guardedSlot()` site in `App/` and `MCP/Server/` has a row at its file and
line in the exception inventory (`.claude/EXCEPTION_INVENTORY.md`), and CI's Exception inventory
workflow fails on a site without a row or a row without a site (`python3 Scripts/check_exception_inventory.py`). An
edit above a site moves its line, so a change to those sources runs the check and updates the rows in the same commit;
a new site is classified there (below a boundary, an expected condition, a broken invariant) before it lands.

### Tests

- A new QTest class is registered in four places, each of which fails silently when missed: the source list in
  `CMakeSources.cmake` (sorted); the runner's include and registry entry in `Tests/Runners/TestWiredpanda.cpp` (without
  it the class does not exist for `test_wiredpanda`); an `add_test` line and the label list in `CMakeLists.txt` (without
  the label, `ctest -L` skips it); and the `ALL_TESTS` list, whose fixture makes the GUI tests wait for every other
  test.
- Every new check is broken on purpose once (an order reversed, a render skipped, a fixed defect put back) and must
  fail before it is trusted.
- Suite defaults: `Application::renderingEnabled` is off, so wires have no paths; tests start on the System theme; the
  first simulation update after a structural edit rebuilds the simulation and starts every new clock HIGH (a rebuild
  keeps an existing clock's level; `Simulation::restart()` starts them all afresh), so a test of a fast path builds
  first; an InputSwitch does not rotate its graphic; `qHash` is seeded per process, so seeds use
  FNV-1a; two random draws in one expression need an explicit order; fonts differ per platform (Noto, DejaVu and
  Liberation Sans all pass, or the font-dependent value is masked); `QDrag::exec()` cannot be driven, so drops are sent
  as events; clipboard tests hold the `clipboard` resource lock.
- Goldens regenerate when `GENERATE_EXPECTED_SNAPSHOTS` is set, even to an empty value, so nothing that runs the suite
  may export it.
- QtTest's watchdog aborts a slot after 300 s and its stack dump can hang the process; long slots run with
  `QTEST_FUNCTION_TIMEOUT` raised and `QTEST_DISABLE_STACK_DUMP=1`. QTest drops every message after 2,000 warnings, so
  a log that is counted needs `-maxwarnings 0`, and a check for "Maximum amount of warnings exceeded".
- Tests of loops and oscillators have timeouts, so a mutant that makes a ring run forever fails instead of hanging.
- A command can delete the element a test holds (an addition's undo, a deletion, a morph's redo), and its freed memory
  still reads as it was here, so a test that reads it afterwards passes locally and fails under CI's ASan and on macOS:
  a test takes what it needs (the id) when it builds the element.
- A test class's name can differ from its file's (`TestLevel6Alu8bit.cpp` holds `TestLevel6ALU8Bit`), and
  `test_wiredpanda` takes the class name. Fixture `.panda` files are read at run time, so changing one needs no rebuild;
  a test source does.
- No absolute wall-time bounds in tests (ratios or counts instead), and CTest labels that match what the test does.

### Fuzzing

The `fuzzer` preset is libFuzzer with ASan and UBSan. `ENABLE_FUZZER` puts `-fsanitize=fuzzer-no-link` on every
target, so libFuzzer is steered by the edges of the code a harness drives, not the harness's alone; the callbacks come
from the harnesses' `-fsanitize=fuzzer` link, so only the harnesses build under the fuzzer presets. A new harness is
registered in both fuzzer presets, the unattended-run script and the coverage report, with its own corpus directory;
each seeded harness checks its seed at start-up and runs once with `-runs=1` as a smoke test;
`Tests/lsan_suppressions.txt` silences third-party leaks (fontconfig, expat, PulseAudio and Qt Multimedia, libdrm,
libavutil); application leaks are fixed, not suppressed. No CI job runs the harnesses, and CI's Sanitizers workflow
ignores changes under `Tests/Fuzz/`: they run on a developer's machine in coverage-guided rounds, a short run of one
harness, then its corpus replayed through the `fuzzer-coverage` build and read with `llvm-cov`, and the harness, seeds or
dictionary changed to reach what it misses, until a round adds nothing; a change that adds or changes a harness lands
after its rounds. `Tests/Fuzz/run-unattended.sh` runs long campaigns for depth.

### Profiling

Instruction counts under callgrind on a relwithdebinfo build, through `Scripts/profile_load.sh`; rendering
compared by CPU profile, not frames per second; GPU frames timed by blocking on the presented frame; high-frequency
events counted with `perf` or counters, not debugger breakpoints. Wall-clock and CPU numbers on a virtual machine vary
12 to 54% from run to run, so a single run proves nothing: runs are interleaved in pairs and only a direction that holds
across all of them is reported, or instructions are counted instead. A running application's CPU share is measured on
a settled process, attached after the load has finished (`perf stat -e task-clock -p`), since `ps`'s CPU figure is an
average since launch that keeps falling for a minute or more as the start-up cost dilutes, and two programs are compared
over matched settle windows.

## Project Structure

- Main project file: `CMakeLists.txt`
- App code: `App/` directory
- Tests: `Tests/` directory with comprehensive test suite
- Test executable: single unified `test_wiredpanda` binary holding every test class (run via `ctest --preset debug`)

## Digital Logic Simulation

### Simulation Type: Hybrid Synchronous Cycle-Based with Event-Driven Clocks

- **Primary Model**: Synchronous cycle-based simulation with fixed 1ms update intervals
- **Secondary Model**: Event-driven clock elements with real-time timing
- **Design Goal**: Educational simplicity prioritizing correctness over timing accuracy

### Core Architecture (`App/Simulation/Simulation.cpp`)

- **Fixed Update Cycle**: 1ms intervals via QTimer for consistent simulation steps
- **Sequential Update Phases** per cycle:
  1. Update input elements (`updateSourceOutputs()`)
  2. Update all logic elements (`updateLogic()`)
  3. Update connections (`updatePort()`)
  4. Update output elements
- **Topological Sorting**: Elements ordered by dependency depth for correct propagation

### Logic Element Behavior

- **Combinational Logic**: Zero-delay immediate updates (AND, OR, NOT, etc.)
- **Sequential Logic**: Synchronous state changes on clock edges (flip-flops, latches)
- **No Propagation Delays**: Logic gates update instantaneously

### Timing Characteristics

- **Clock Elements**: Only true event-driven components with configurable frequencies
- **Logic Gates**: Immediate response, no timing simulation
- **Sequential Elements**: Edge-triggered state changes; a data change inside an edge's round reads Unknown (a setup violation), with no timing margins modelled
- **Update Order**: Priority-based topological sorting prevents race conditions

### Code Evidence

```cpp
// Fixed 1ms simulation cycle (App/Simulation/Simulation.cpp)
m_timer.setInterval(1ms);

// Immediate combinational logic with 4-state Status (andGate, App/Simulation/KernelLogic.cpp)
if (!element.simUpdateInputsAllowUnknown()) {
    return;
}
element.setOutputValue(StatusOps::statusAndAll(element.simInputs()));  // Zero delay

// Real-time clock timing (ClockTiming::update) — advance by exactly one
// half-period so accumulated drift doesn't skew the frequency
if (const auto interval = halfPeriodOf(element); elapsed > interval) {
    phase.start += interval;
    element.setOn(!element.isOn());
}
```

### Implementation Classification

- **Abstraction Level**: Functional simulation (no timing details)
- **Update Model**: Synchronous with topological ordering
- **Delay Model**: Zero-delay for logic, real-time for clocks
- **Target Audience**: Educational/demonstration use
- **IMPORTANT**: Always prefer fixing code logic over changing tests to conform to incorrect behavior

### Conceptual Correctness Assessment

#### ✅ **Educationally Sound Design**

- **Boolean Logic**: Correctly implements all fundamental logic operations
- **Combinational Circuits**: Proper dependency ordering via topological sorting
- **Sequential Logic**: Accurate edge-triggered state machine behavior
- **Circuit Topology**: Correct signal flow and causality relationships
- **Functional Verification**: Reliable testing of digital logic concepts

#### ✅ **Correct Abstractions for Learning**

- **Zero-delay model** eliminates timing complexity for beginners
- **Immediate feedback** enhances educational interaction
- **Race condition prevention** via priority-based update ordering

#### ⚠️ **Deliberate Real-World Omissions**

- **No propagation delays**: Real gates have nanosecond delays
- **No setup/hold margins**: Real flip-flops need timing margins; a data change inside an edge's round reads Unknown (a violation), and no margin is modelled otherwise
- **No hazards/glitches**: Real circuits can have temporary incorrect outputs
- **No clock domain issues**: Real systems have multiple clocks and skew
- **No physical limitations**: Missing fan-out, drive strength, power concerns

#### 🎯 **Educational Target Alignment**

- **Perfect for**: Boolean algebra, combinational design, sequential concepts
- **Not intended for**: Timing analysis, synchronization, physical implementation
- **Design Philosophy**: Teach logic functionality before implementation complexity

#### **Verdict: Conceptually Correct for Educational Purpose**

The simulation accurately represents **ideal digital logic behavior** while deliberately abstracting **physical implementation details**. This approach is pedagogically sound - students learn fundamental concepts correctly without being overwhelmed by timing complexities that would obscure the core logic principles.

## Exercise/Tour Content

Two JSON-driven, in-app learning features share one architecture:

- **Exercises** (`App/Exercise/`): circuit-building challenges validated against the live `Scene` (`App/Resources/Exercises/*.json`).
- **Tours** (`App/Tour/`): guided UI walkthroughs with a spotlight overlay (`App/Resources/Tours/*.json`).

### Content discovery: flat directory scan, not hardcoded lists

There is no separate browser dialog class — `MainWindow::populateContentMenu()` rebuilds the
**Learn → Exercises**/**Tours** submenu every time it's about to show (`QMenu::aboutToShow`,
wired up in `MainWindow::setupExercisesMenu()`/`setupToursMenu()`), calling
`ExerciseTourResources::discover("Exercises")`/`discover("Tours")` (`App/Core/ExerciseTourResources.h`)
each time. `discover()` merges four sources rather than one: the built-in bundled content
(`scan(":/Exercises")`, mirroring `LanguageManager::availableLanguages()`'s
`QDir(prefix).entryList({"*.json"}, QDir::Files)` pattern) plus three real, on-disk,
end-user-writable locations — see below. Dropping a new built-in `.json` file into
`App/Resources/Exercises/` or `App/Resources/Tours/` (with a globally unique `id`) is picked up
automatically on the next reconfigure — no C++ or `.qrc` edits.

### End-user-writable discovery: three locations, two audiences

Built-in content only solves *contributor* flexibility (source-tree + reconfigure). Getting a
custom exercise or tour into an already-*compiled* app needs a real filesystem location, and
this splits by audience — deliberately kept separate, not merged into one "user folder":

- **`ExerciseTourResources::preferredContentDir(category)`** — what the **"Open My
  Exercises/Tours Folder"** menu action (added by `populateContentMenu()` at the top of each
  submenu) opens: the install-relative folder next to the app (mirrors
  `MainWindow::setupExamplesMenu()`'s per-platform search paths, parameterized instead of
  hardcoded to `"Examples"`), or, if that isn't writable (e.g. installed under Program Files
  without admin rights), a `Documents/wiRedPanda/<category>` fallback created only at that
  point. Both are simple, visible, end-user-facing locations.
- **`ExerciseTourResources::managedContentDir(category)`** — `QStandardPaths::AppDataLocation + "/" + category"` (same idiom as `Workspace.cpp`'s autosaves folder). Reserved *exclusively* for a
  teacher/IT admin to pre-provision content in a managed classroom install. `discover()` scans
  it, but **no code path ever opens or is allowed to fall back into it from the button** — that
  invariant is deliberate and is exercised by
  `TestExerciseTourResources::testPreferredContentDirReturnsWritablePathOutsideManagedDir`.

`discover()`'s merge order is built-in → AppData → install-relative → Documents fallback; a
colliding `id` is dropped from whichever source loses, via the testable `mergeUnique()` seam,
never silently overwriting an earlier entry.

### Resource embedding: CMake glob, no `.qrc`

Exercise/Tour JSON is intentionally **not** listed in a `.qrc` (`rcc` can't glob, which would reintroduce the hardcoded-list problem). `CMakeLists.txt` globs the folders with `CONFIGURE_DEPENDS` and calls the target-based `qt6_add_resources(wiredpanda_resources "<name>" PREFIX ... BASE ... FILES ...)` API directly on the `wiredpanda_resources` OBJECT library, after it exists.

### i18n: a separate Weblate "JSON file" component

Step text never passes through `tr()`. `App/Resources/Translations/ExerciseTour/en.json` is the generated, committed English-source catalog (`Scripts/generate_exercise_tour_catalog.py`), keyed `<fileId>.title`, `<fileId>.description`, `<fileId>.<stepKey>.instruction`/`.hint` (Exercises) or `.title`/`.body` (Tours). Every translatable step has a stable, contributor-authored `"key"` used only to build these keys — never read by engine logic. `ExerciseTour/<lang>.json` files are Weblate-managed and embedded at `:/i18n/ExerciseTour/<lang>.json`. `ExerciseTourResources::translate(key, fallbackEnglish)` reloads the small catalog fresh on every call (no cache) — cheap given usage frequency (dialog open / exercise or tour start), and always falls back to the raw English text.

See `App/Resources/Exercises/README.md` and `App/Resources/Tours/README.md` for the full schema and the closed `target`/`click` vocabulary.

## Development Container

- **Ubuntu 24.04 LTS** based development environment
- **Location**: `.devcontainer/` directory with full configuration
- **Features**:
  - GCC 13+ with C++20 support (Ubuntu 24.04's default `build-essential`), Qt 6.12.1 pinned
  - CMake and build tools pre-configured
  - VS Code extensions for C++/Qt development
- **Usage**: Open project in VS Code and select "Reopen in Container"
- **Testing**: Supports headless test execution

## Release Pipeline (`.github/workflows/deploy.yml`)

Not part of the dev container — this runs on CI when cutting a release:

- **Sentry Integration**: Comprehensive crash reporting with platform-specific backends
  - **Ubuntu/Windows**: Crashpad backend with handler process
  - **macOS**: Breakpad backend (in-process, sandbox-compatible)
  - **SDK Caching**: Reduces build time by ~80% on cache hits
  - **Artifact Validation**: Automatic verification of release packages and required libraries
- **Release Artifacts**: AppImage (Ubuntu), ZIP (Windows), DMG (macOS) with embedded crash reporting

## Analysis & Fix Documentation Protocol

- **IMPORTANT**: Whenever analyzing or fixing issues, create/update markdown documentation for progress tracking
- **Documentation Location**: Store all analysis markdowns in `.claude/` directory to avoid root bloat
- **Sentry Integration**: Connected to wiredpanda project (see `.github/workflows/deploy.yml`)
  - Debug symbols uploaded automatically on release
  - Platform-specific backends for optimal crash reporting
  - Comprehensive artifact validation before release
- **GitHub Project Integration**: GIBIS-UNIFESP organization project #1 "wiRedPanda" (public)
  - **Project URL**: <https://github.com/orgs/GIBIS-UNIFESP/projects/1>
  - **Access**: Available via `gh project` commands with authentication
  - **Fields**: Status, Priority, Size, Assignees, Labels, Milestones, etc.
- **Analysis Reports**: Store comprehensive crash analysis in dedicated markdown files (e.g., `.claude/SENTRY_CRASH_ANALYSIS.md`)
- **Fix Tracking**: Document root causes, code locations, and implemented solutions for future reference
- **Issue Reference**: Always include Sentry issue IDs (e.g., WIREDPANDA-J) in commit messages to auto-close issues

## Code Style Standards

- **Trailing Newline**: All source files must end with a single trailing newline byte (`\n`) — POSIX convention, satisfies git's "no newline at end of file" warning, and matches what `black`, `pycodestyle`/`flake8` (W391), and `pylint` (C0305) expect. Enforced by `Scripts/fix_style.py`.
- **Line Trimming**: All lines must have trailing whitespace trimmed (no spaces/tabs at line ends)
- **Documentation Comments** (Doxygen C++ style):
  - Single-line documentation: Use `///` (e.g., `/// Brief description`)
  - Multi-line documentation: Use `/** ... */` (e.g., `/** \brief ... \details ... */`)
  - Do NOT use `//!` style — all instances have been converted to `///`
- **File Types**: Applies to all code files (.cpp, .h, .yml, .yaml, .cmake, CMakeLists.txt, .sh, .py, .js, .ts, .md, etc.)
