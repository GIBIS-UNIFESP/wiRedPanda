// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Graphic element for the real-time clock input.
 */

#pragma once

#include <chrono>

#include "App/Element/GraphicElementInput.h"

/**
 * \class Clock
 * \brief Event-driven real-time clock input element.
 *
 * \details Toggles its output at a configurable frequency (Hz) and optional
 * initial phase delay.  The clock is the only element driven by wall-clock time
 * rather than the synchronous simulation cycle.
 */
class Clock : public GraphicElementInput
{
    Q_OBJECT

public:
    /// Default output frequency in Hz. Single source of truth: used by the
    /// m_frequency/m_interval member initializers and serialization's
    /// default-elision check.
    static constexpr double kDefaultFrequency = 1.0;

    /// Half-period (the duration of one HIGH or LOW phase) for \a freq Hz: the full
    /// period is 1/freq seconds, so each phase lasts 1/(2·freq). Shared by the
    /// m_interval member initializer and setFrequency() so the two derivations can
    /// never diverge. Callers guard the input (see setFrequency()); this assumes a
    /// positive, finite \a freq.
    static constexpr std::chrono::microseconds halfPeriod(const double freq)
    {
        using namespace std::chrono_literals;
        return std::chrono::duration_cast<std::chrono::microseconds>(1s / (2 * freq));
    }

    // --- Lifecycle ---

    /// Constructs the element with optional \a parent.
    explicit Clock(QGraphicsItem *parent = nullptr);

    // --- State Queries ---

    /// Returns \c true if the clock output is currently logic-high.
    bool isOn(const int port = 0) const override;
    /// Returns the clock frequency in Hz.
    double frequency() const override;
    /// Returns the clock phase delay as a fraction of the period, in [-1, 1]. Negative
    /// delays advance the clock; positive delays retard it (see setDelay()).
    double delay() const override;
    /// Returns a summary string of the clock's current frequency and delay settings.
    QString genericProperties() override;

    // --- State Setters ---

    /// Drives all output ports logic-high.
    void setOn() override;
    /// Drives all output ports logic-low.
    void setOff() override;

    // Bring the base setOn(bool, int) overload into scope (hidden by setOn() above).
    using GraphicElementInput::setOn;

    /// Sets the clock output frequency to \a freq Hz, when acceptsFrequency().
    void setFrequency(const double freq) override;
    /// Returns whether \a freq is finite and positive with a half period of at least a microsecond.
    bool acceptsFrequency(const double freq) const override;
    /// Sets the clock phase delay to \a delay (fraction of period), clamped to [-1, 1].
    /// Negative delays advance the clock (trigger earlier); positive delays delay it.
    void setDelay(const double delay) override;

    // --- Simulation ---

    /// Resets the clock phase reference to \a globalTime.
    void resetClock(std::chrono::steady_clock::time_point globalTime);
    /// Returns \c true once resetClock() has given the clock a phase, which a rebuild of the simulation keeps.
    bool hasPhase() const { return m_hasPhase; }
    /// Shifts the clock phase reference forward by \a pause, preserving the current output
    /// level and the position within the period. Used to resume after a pause: unlike
    /// resetClock(), which forces the output HIGH and restarts the phase, this keeps the
    /// waveform exactly where it stopped while still preventing a burst of missed toggles.
    void shiftClock(std::chrono::steady_clock::duration pause);
    /// Advances the clock state based on elapsed time since \a globalTime.
    void updateClock(std::chrono::steady_clock::time_point globalTime);

    // --- Visual ---

    /// \reimp
    QList<std::pair<int, QString>> appearanceStates() const override;

    // --- Serialization ---

    /// \reimp
    void readTrailer(QDataStream &stream, const SerializationContext &context, GraphicElementRecord &record) const override;
    void applyTrailer(const GraphicElementRecord &record, SerializationContext &context) override;
    /// \reimp
    void save(QDataStream &stream, SerializationOptions options) const override;

private:
    // --- Members ---

    double m_delay = 0;
    double m_frequency = kDefaultFrequency;
    /// Must carry an initializer: chrono::duration's default constructor leaves the
    /// tick count uninitialized (unlike m_startTime below, whose time_point default
    /// is the clock epoch).
    std::chrono::microseconds m_interval = halfPeriod(kDefaultFrequency);
    std::chrono::steady_clock::time_point m_startTime;
    bool m_hasPhase = false;
};
