// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/UI/PanelSize.h"

#include <QLayout>
#include <QWidget>

void setPanelWidth(QWidget *panel, const int width)
{
    // The style sheets set the fonts, and only polished widgets have them
    const auto children = panel->findChildren<QWidget *>();
    for (auto *child : children) {
        child->ensurePolished();
        child->updateGeometry();
    }
    auto *layout = panel->layout();
    layout->invalidate();
    layout->activate(); // Also forgets the sizes in the rows of the layout

    // Without any text that wraps, the layout has no height for a width
    const int height = layout->hasHeightForWidth() ? layout->totalHeightForWidth(width) : layout->totalSizeHint().height();
    panel->resize(width, height);
}
