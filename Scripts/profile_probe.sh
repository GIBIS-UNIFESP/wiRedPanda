#!/usr/bin/env bash
# Copyright 2015 - 2026, GIBIS-Unifesp and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Counts the instructions of one phase of Tests/Perf/TestPerfProbe.cpp under callgrind.
# Usage: Scripts/profile_probe.sh <phase|all|baseline|extents|memory> [file.panda] [tree]
#
#   phase      load        open a file: read it into a workspace and build its simulation
#              loadframes  open a file in a view already on screen, then 3 frames at 1:1 and 3 zoomed to fit
#              idle        one simulation tick with nothing changed
#              addwire     add one wire as completing one does, then the tick that rebuilds the simulation
#              undo        undo that wire, then the tick
#              move        move one element 64 units as a drag does, then the tick
#              delete      delete one element as the Delete key does, then the tick
#              frames      3 frames at 1:1, then 3 zoomed to fit
#              pan         2 frames at 1:1, then 8 more, each after scrolling 48 pixels
#              run         the circuit simulated for 8 ticks of 501 ms, its time stepped by the probe so a 1 Hz clock
#                          flips at each, a frame painted at 1:1 after every tick
#              runfit      the same, zoomed to fit
#              extents     (not under valgrind) print how many wires fall in each length range
#              memory      (not under valgrind) the bytes that copies of the three IC components costing most hold: the
#                          heap once loaded and after a simulated second, the simulation state and the undo snapshot;
#                          file is ignored
#              all         every phase above but extents and memory, at once
#              baseline    run and runfit on clocked_2000, combinational_1000 and ic_heavy, at once, then memory: the
#                          baseline every plan records at its end (.claude/RENDERING_BASELINE.md); file is ignored
#   file       the circuit; default is the PROBE_FILE environment variable, else Tests/Fixtures/Perf/clocked_2000.panda
#   tree       a checkout holding build-relwithdebinfo/test_wiredpanda (default: this one), such as a worktree of an
#              earlier commit that has the probe, to measure the same phase before a change
#
# run and runfit fail unless the circuit does what the PROBE_KIND environment variable declares: "clocked" (when unset),
# a circuit with a clock, every clock flipping at every tick, or "rest", one with no clock and no output changing after
# the first tick. baseline declares each of its circuits itself.
#
# memory loads as many copies as each number in the PROBE_COPIES environment variable, "1 10" when unset, and the cost
# of one more copy is taken from the smallest to the largest. The components run one after another, since a copy can take
# hundreds of megabytes: more copies than the machine's memory holds would swap. The heap is read through glibc.
#
# Each phase runs in its own valgrind process and only the phase's function is collected (--toggle-collect),
# so the load and settling before it are not counted and numbers compare between builds. Frames are painted
# through the workspace's own view off screen, with wire antialiasing held on. Qt's hashes are seeded with 0, so a
# table is walked in the same order in every run. A count does not depend on the machine's load, so phases run at
# once, one core each, each with its own settings directory. Two runs of one build still differ, by up to 0.07% when
# last measured, so a difference between builds as small as that shows nothing.
#
# The test binary is run directly: the probe is skipped unless WIREDPANDA_PERF_PROBE is set, which only this script
# sets, and CTest presets of schema version 3 ignore a filter, so a preset cannot pick one phase.
#
# Builds against build-relwithdebinfo (cmake --build --preset relwithdebinfo), whose symbols name the phases.
# Callgrind output is written under Scripts/profiling-out/; the table goes to stdout.

set -euo pipefail

USAGE="usage: $0 <load|loadframes|idle|addwire|undo|move|delete|frames|pan|run|runfit|extents|memory|all|baseline> [file.panda] [tree]"
PHASE="${1:?$USAGE}"
FILE="${2:-${PROBE_FILE:-}}"
TREE="$(cd "${3:-$(dirname "${BASH_SOURCE[0]}")/..}" && pwd)"
BINARY="$TREE/build-relwithdebinfo/test_wiredpanda"

if [[ ! -x "$BINARY" ]]; then
    echo "Missing $BINARY - build it first: cmake --build --preset relwithdebinfo" >&2
    exit 1
fi

# The circuit's absolute path, which the probe reads relative to nothing
absolute() {
    if [[ ! -f "$1" ]]; then
        echo "No such file: $1" >&2
        exit 1
    fi
    echo "$(cd "$(dirname "$1")" && pwd)/$(basename "$1")"
}

if [[ -n "$FILE" ]]; then
    FILE="$(absolute "$FILE")"
fi

OUT_DIR="$TREE/Scripts/profiling-out"
mkdir -p "$OUT_DIR"
SCRATCH="$(mktemp -d)"
trap 'rm -rf "$SCRATCH"' EXIT

# Off screen, with hashes seeded alike, and no Qt Test watchdog: a phase under valgrind can run for minutes, and the
# watchdog's stack dump can hang the process.
export QT_QPA_PLATFORM=offscreen
export QT_HASH_SEED=0
export WIREDPANDA_PERF_PROBE=1
export QTEST_FUNCTION_TIMEOUT=7200000
export QTEST_DISABLE_STACK_DUMP=1

# phase -> "test function:function whose instructions are collected"
declare -A PHASES=(
    [load]="load:phaseLoad"
    [loadframes]="loadThenFrames:phaseLoadThenFrames"
    [idle]="idleTick:phaseIdleTick"
    [addwire]="addWire:phaseAddWire"
    [undo]="addWireThenUndo:phaseUndo"
    [move]="moveElement:phaseMove"
    [delete]="deleteElement:phaseDelete"
    [frames]="frames:phaseFrames"
    [pan]="pan:phasePan"
    [run]="run:phaseRun"
    [runfit]="runFitted:phaseRunFitted"
)
ORDER=(load loadframes idle addwire undo move delete frames pan run runfit)

# What a run measures, unless baseline declares it
KIND="${PROBE_KIND:-clocked}"

# Counts one phase, on a circuit of kind $2 at $3 (the probe's default when empty), and prints its row
run_phase() {
    local name="$1"
    local kind="$2"
    local file="$3"
    local spec="${PHASES[$name]}"
    local test_function="${spec%%:*}"
    local collected="${spec##*:}"
    local circuit
    circuit="$(basename "${file:-clocked_2000.panda}" .panda)"
    local out_file="$OUT_DIR/probe_${name}_${circuit}_$$.out"
    local config
    config="$(mktemp -d -p "$SCRATCH")"
    local log
    # "::name(" matches the function and its compiler clones, never a longer name that starts the same way:
    # phaseLoad does not match phaseLoadThenFrames.
    log="$(cd "$TREE" && PROBE_FILE="$file" PROBE_KIND="$kind" XDG_CONFIG_HOME="$config" valgrind --tool=callgrind \
        --callgrind-out-file="$out_file" --toggle-collect="*::${collected}(*" \
        "$BINARY" TestPerfProbe "$test_function" 2>&1 || true)"
    if ! grep -q "^PASS   : TestPerfProbe::${test_function}()" <<<"$log"; then
        echo "phase $name on $circuit failed:" >&2
        tail -20 <<<"$log" >&2
        return 1
    fi
    local ir
    ir="$(sed -n 's/.*Collected *: *\([0-9]*\).*/\1/p' <<<"$log" | tail -1)"
    if [[ -z "$ir" || "$ir" == 0 ]]; then
        echo "phase $name on $circuit collected no instructions: no function matched *::${collected}(*" >&2
        return 1
    fi
    printf '%-12s %-20s %17s Ir   %s\n' "$name" "$circuit" "$(printf "%'d" "$ir")" "$(basename "$out_file")"
}

# Counts each "phase|kind|file" given at once, one valgrind process each, and prints their rows in the order given
run_at_once() {
    local -a pids=()
    local i=0
    local name kind file
    for job in "$@"; do
        IFS='|' read -r name kind file <<<"$job"
        run_phase "$name" "$kind" "$file" >"$SCRATCH/row_$i" 2>&1 &
        pids+=("$!")
        i=$((i + 1))
    done
    local failed=0
    for pid in "${pids[@]}"; do
        wait "$pid" || failed=1
    done
    for ((j = 0; j < i; j++)); do
        cat "$SCRATCH/row_$j"
    done
    return "$failed"
}

# Measures the memory of each component's copies, one process after another, and prints their lines
run_memory() {
    local component config log
    for component in level9_cpu_16bit_risc level9_single_cycle_cpu_8bit level9_multi_cycle_cpu_8bit; do
        config="$(mktemp -d -p "$SCRATCH")"
        log="$(cd "$TREE" && PROBE_COPIES="${PROBE_COPIES:-1 10}" XDG_CONFIG_HOME="$config" \
            "$BINARY" TestPerfProbe "memory:$component" 2>&1 || true)"
        if ! grep -q "^PASS   : TestPerfProbe::memory(${component})" <<<"$log"; then
            echo "memory of $component failed:" >&2
            tail -20 <<<"$log" >&2
            return 1
        fi
        sed -n 's/.*) MEMORY /memory       /p' <<<"$log"
    done
}

case "$PHASE" in
    memory)
        run_memory
        ;;
    extents)
        (cd "$TREE" && PROBE_FILE="$FILE" "$BINARY" TestPerfProbe wireExtents 2>&1) | sed -n '/WIRE EXTENTS/,/^PASS/p' | sed '$d'
        ;;
    all)
        jobs=()
        for name in "${ORDER[@]}"; do
            jobs+=("$name|$KIND|$FILE")
        done
        run_at_once "${jobs[@]}"
        ;;
    baseline)
        # The counts depend on these as well as on the build (the glibc routines Qt calls, the SIMD paths valgrind
        # reports, the fonts the labels draw with), so each baseline prints them for its row.
        echo "valgrind: $(valgrind --version)"
        echo "glibc: $(ldd --version 2>&1 | head -1)"
        echo "cpu: $(awk -F': ' '/model name/ {print $2; exit}' /proc/cpuinfo)"
        echo "sans-serif: $(fc-match sans-serif)"
        fixtures="$TREE/Tests/Fixtures/Perf"
        jobs=()
        for circuit in clocked_2000:clocked combinational_1000:rest ic_heavy:clocked; do
            for name in run runfit; do
                jobs+=("$name|${circuit#*:}|$(absolute "$fixtures/${circuit%:*}.panda")")
            done
        done
        run_at_once "${jobs[@]}"
        run_memory
        ;;
    *)
        if [[ -z "${PHASES[$PHASE]:-}" ]]; then
            echo "$USAGE" >&2
            exit 1
        fi
        run_phase "$PHASE" "$KIND" "$FILE"
        ;;
esac
