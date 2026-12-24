// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief The interface the model has an element's pictures loaded through.
 */

#pragma once

#include <optional>

#include <QtGlobal>

class QString;

/// A picture file as it was when the installed PictureLibrary loaded it.
enum class PictureId : quint32 {};

/**
 * \class PictureLibrary
 * \brief What the model asks to load a picture.
 * \details Which pictures an element has is part of the circuit. What is in them is not: presentation keeps and draws
 * them, and the model holds ids. Presentation implements this and installs it with BodyMeasure and BodyPainter
 * (installPresenters()), before the program makes an element.
 */
class PictureLibrary
{
public:
    virtual ~PictureLibrary() = default; // LCOV_EXCL_LINE -- what is installed is never destroyed

    /// Loads the file or the resource \a path. Its id is the same each time until the file changes; none if it is not
    /// there or is not a picture.
    virtual std::optional<PictureId> load(const QString &path) const = 0;

    /// Makes \a library the one installed() returns. It has to outlive every element.
    static void install(const PictureLibrary *library);

    /// The library installed. With none, a debug build stops: the program did not call installPresenters(). A release
    /// build goes on without pictures.
    static const PictureLibrary &installed();
};
