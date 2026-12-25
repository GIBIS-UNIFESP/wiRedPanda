// Copyright 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief The colours an LED and a display take, and the cycle that steps through them.
 */

#pragma once

#include <QStringList>

/**
 * \namespace ElementColour
 * \brief The names a colour parameter (ParamId::Colour) offers, and their order.
 */
namespace ElementColour {

/// The names, in their index order: White, Red, Green, Blue and Purple.
const QStringList &names();

/// Returns the index of \a name among names(); 0, White's, for any other name.
int indexOf(const QString &name);

/// Returns the name after \a name, White after the last one and after any name not among names().
QString next(const QString &name);

/// Returns the name before \a name, the last one before White; White for any name not among names().
QString previous(const QString &name);

} // namespace ElementColour
