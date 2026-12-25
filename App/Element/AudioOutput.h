// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief AudioOutput: the parameters of the two types that make a sound, the buzzer and the audio box.
 */

#pragma once

#include <QString>

#include "App/Element/Parameters.h"

class Element;

/// The elements hold only what is to be heard; AudioService is what plays it. A buzzer has a tone, and a box a file.
namespace AudioOutput {

/// The sound of a box that has been given none, or one that cannot be read.
inline constexpr const char *builtInSound = ":/Components/Output/Audio/wiredpanda.wav";

/// The tone of a new buzzer in Hz, the note C6.
inline constexpr double buzzerFrequency = 1047.0;

/// The volume of a new buzzer. A pure tone is harsh, hence less than a box's.
inline constexpr double buzzerVolume = 0.35;

/// The volume of a new box.
inline constexpr double boxVolume = 0.5;

/// Whether there is sound now (ParamId::Playing). The simulation sets it from the input, no file keeps it, and the
/// picture shows it, in its second slot while there is.
ParamSpec playingSpec();

/// The volume (ParamId::Volume), from 0 to 1 and \a defaultVolume in a new element. It refuses what is not finite, and
/// puts any other value through volumeTaken().
ParamSpec volumeSpec(double defaultVolume);

/// \a volume as it is kept. Files from when it was a float hold that float written out as a double: it becomes again
/// the short decimal that was meant. A value that is no float stays as it is. It must be finite.
double volumeTaken(double volume);

/// Tunes \a buzzer to a note, which is how older files give the tone; an empty name leaves it as it is.
void setNote(Element &buzzer, const QString &note);

/// The frequency in Hz of a note by its name, and that of C6 for a name that is no note.
int noteToFrequency(const QString &note);

} // namespace AudioOutput
