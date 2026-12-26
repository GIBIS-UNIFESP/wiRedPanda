// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestTextToolBar : public QObject
{
    Q_OBJECT

private slots:
    void testOnlyWhileEditing();
    void testDestroyedWithAnOpenMenu();
    void testButtonsKeepTheKeyboard();
    void testButtonsShowTheFormatting();
    void testStyleMenu();
    void testColorMenu();
    void testAlignmentMenu();
    void testNewTable();
    void testTableMenu();
    void testWholeEditIsOneUndoStep();
    void testStaysOverTheText();
    void testTwoRowsOnANarrowCanvas();
    void testCanvasIgnoresClicksOnIt();
    void testThemeChangesWhileEditing();
};
