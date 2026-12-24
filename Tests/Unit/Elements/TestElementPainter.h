// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

/// What ElementPainter draws of an element, compared pixel by pixel: the selection below the body, both in the theme
/// handed over, and the same as the element draws of itself.
class TestElementPainter : public QObject
{
    Q_OBJECT

private slots:
    void cleanup();

    void testTheSelectionIsBelowTheBody();
    void testTheThemeHandedOverIsTheOneDrawnIn_data();
    void testTheThemeHandedOverIsTheOneDrawnIn();
    void testAnItemDrawsItselfInTheCurrentTheme();
};
