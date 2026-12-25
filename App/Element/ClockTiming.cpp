// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/ClockTiming.h"

#include "App/Element/Element.h"

namespace ClockTimingDetail {

/// The half-period of the frequency of \a element.
std::chrono::microseconds halfPeriodOf(const Element &element)
{
    return ClockTiming::halfPeriod(element.param<double>(ParamId::Frequency));
}

} // namespace ClockTimingDetail

namespace ClockTiming {

using ClockTimingDetail::halfPeriodOf;

void reset(Element &element, const std::chrono::steady_clock::time_point globalTime)
{
    // Start clocks in the HIGH state; the first transition happens after one half-period
    element.setOn(true);
    // The delay is a fraction of the full period, twice the half-period: moving the phase's start by it, backward for a
    // negative delay, shifts the waveform
    const auto fullPeriod = static_cast<double>((2 * halfPeriodOf(element)).count());
    const double delay = element.param<double>(ParamId::Delay);
    const std::chrono::microseconds offset(static_cast<std::chrono::microseconds::rep>(delay * fullPeriod));
    element.clockPhase() = {.start = globalTime + offset, .set = true};
}

bool hasPhase(const Element &element)
{
    return element.clockPhase().set;
}

void shift(Element &element, const std::chrono::steady_clock::duration pause)
{
    // The wall clock advanced by the pause while the simulation was stopped, so the phase moves forward by as much:
    // update() then sees the time elapsed within the half-period that it saw at the moment of the pause. The level is
    // left as it is (no forced HIGH, no injected edge) and no missed toggles fire in a burst.
    element.clockPhase().start += pause;
}

void update(Element &element, const std::chrono::steady_clock::time_point globalTime)
{
    if (element.isLocked()) {
        return;
    }

    ElementSimState::ClockPhase &phase = element.clockPhase();
    const auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(globalTime - phase.start);

    // A gap this large means the wall clock jumped far ahead without an intervening
    // Simulation::stop()/start() cycle (which moves the phase with the pause, see
    // shift()) — e.g. the OS suspended the process while the simulation's QTimer stayed "active".
    // Left to the single-step path below, replaying the backlog would toggle once per
    // subsequent 1 ms tick until caught up: for a long gap, a burst of thousands of rapid,
    // unrealistic toggles feeding into any connected sequential logic. Resync immediately
    // instead, on this very first tick after the gap, so the burst never starts. The threshold
    // is a fixed wall-clock duration, not a multiple of the half-period — scaling it to the
    // half-period would fire this path on entirely ordinary jitter for high-frequency clocks
    // (e.g. a 100 Hz clock's 5 ms half-period means even a benign 20+ ms hiccup would look like a
    // "large" multiple), which is not the gap this guards against.
    constexpr auto maxCatchUpGap = std::chrono::seconds(5);
    if (elapsed > maxCatchUpGap) {
        reset(element, globalTime);
        return;
    }

    // The half-period is the time per HIGH or LOW phase. Advancing by exactly one, rather than to globalTime, keeps
    // accumulated drift from skewing the clock's frequency over time.
    if (const auto interval = halfPeriodOf(element); elapsed > interval) {
        phase.start += interval;
        element.setOn(!element.isOn());
    }
}

} // namespace ClockTiming
