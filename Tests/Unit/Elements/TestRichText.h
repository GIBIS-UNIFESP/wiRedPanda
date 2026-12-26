// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestRichText : public QObject
{
    Q_OBJECT

private slots:
    void testHtmlStaysTheSame_data();
    void testHtmlStaysTheSame();
    void testHtmlWrittenByHand_data();
    void testHtmlWrittenByHand();
    void testDamagedHtml_data();
    void testDamagedHtml();
    void testHugeTableIsCut();
    void testPlainText();
    void testWhatIsPlain();
    void testMainStyle();
    void testPastedHtml_data();
    void testPastedHtml();
    void testPastedHtmlLoadsNothing();
    void testLook();
    void testState();
    void testWordFormats();
    void testStyleAndAlignment();
    void testEnter();
    void testLists();
    void testNumbersGoOn();
    void testSpaceAboveHeadings();
    void testInsertTable();
    void testTableCells();
    void testTableRowsAndColumns();
    void testInsertContent();
    void testCopySelection();
    void testRandomEdits();
};
