// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>
#include <QTest>

class TestElementPalette : public QObject
{
    Q_OBJECT

private slots:

    void testPaletteSearch();
    void testPaletteRebuild();
    void testElementLabelHasDescriptiveTooltip();
    void testTheMemoryTabsIconsFollowTheTheme();
    void testAccessibleNameSet(); // #14 accessibility sweep

    void testPopulateFallsBackToFirstTabWhenIoTabIsMissing();
    void testSearchFirstPassMatchesByInternalTypeKeyword();
    void testSearchSecondPassMatchesByTranslatedNameOnly();
    void testSearchThirdPassMatchesByIcFullFileName();
    void testEveryLabelFollowsTheTheme();
};
