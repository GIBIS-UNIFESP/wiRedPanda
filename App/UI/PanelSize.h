// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Size of the panels with wrapped texts that float over other widgets.
 */

#pragma once

class QWidget;

/// Gives \a panel this width, and the height that its texts need there. It must have a layout.
void setPanelWidth(QWidget *panel, int width);
