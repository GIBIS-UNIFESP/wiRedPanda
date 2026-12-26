// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestText : public QObject
{
    Q_OBJECT

private slots:
    void testDefaults();
    void testTypingSeveralLines();
    void testTypingKeysStayInTheText();
    void testClickElsewhereKeepsTheText();
    void testPasteKeepsSupportedFormatting();
    void testCopyBetweenTexts();
    void testDropWords();
    void testFormattingKeys();
    void testTabInTables();
    void testTypingAroundTables();
    void testUndoWhileTyping();
    void testJoiningParagraphs();
    void testDeletedWhileTyping();
    void testDropPlacesTextAtCursorAndStartsTyping();
    void testEndsUnderAPointerThatNeverMoved();
    void testLongTextWrapsByItself();
    void testHandleSetsTheWidth();
    void testStylesChangeTheSize();
    void testTableWiderThanTheText();
    void testAlignmentUsesTheWholeWidth();
    void testColorsFollowTheTheme();
    void testRotationKeepsTextUpright();
    void testWordColorsAreReadableOnNotes();
    void testSaveAndLoad();
    void testPlainTextsAreSavedAsBefore();
    void testDamagedFormattingKeepsTheWords();
    void testTextsFromOlderVersions();
    void testInvalidPropertiesAreCorrected();
    void testPanelChangesTheText();
    void testPanelKeepsTheFormatting();
    void testPanelFollowsUndo();
    void testPanelWithDifferentTexts();
    void testPanelHidesColorsThatDiffer();
    void testShortcutsStepThroughStylesAndColors();
};
