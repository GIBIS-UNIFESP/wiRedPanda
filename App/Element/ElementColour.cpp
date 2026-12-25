// Copyright 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/ElementColour.h"

#include <algorithm>

const QStringList &ElementColour::names()
{
    static const QStringList names{"White", "Red", "Green", "Blue", "Purple"};
    return names;
}

int ElementColour::indexOf(const QString &name)
{
    return std::max(0, static_cast<int>(names().indexOf(name)));
}

QString ElementColour::next(const QString &name)
{
    // A name not in the list is at -1, whose next is the first one
    return names().at((names().indexOf(name) + 1) % names().size());
}

QString ElementColour::previous(const QString &name)
{
    const auto index = names().indexOf(name);
    if (index < 0) {
        return names().constFirst();
    }
    return (index == 0) ? names().constLast() : names().at(index - 1);
}
