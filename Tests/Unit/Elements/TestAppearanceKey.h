// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

/// The appearance keys of bodies that TestElementBodySnapshot, which compares every key with what is drawn, has no
/// state for; and how two keys compare.
class TestAppearanceKey : public QObject
{
    Q_OBJECT

private slots:
    void testATextsKeyHasTheHintAsTranslated();
    void testADisplaysColourIsInItsKeyWhileASegmentIsLit();
    void testADialsKeyTellsHowManyMarksItHas();
    void testATurnIsTheSameHoweverManyTimesAround();
    void testKeysAreComparedExactly();
};
