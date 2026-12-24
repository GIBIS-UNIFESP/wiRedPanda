// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

/// ElementPictures: what it loads, and the variants it makes and keeps of each picture;
/// and which of them an element shows, by its slot and by the theme.
class TestElementPictures : public QObject
{
    Q_OBJECT

private slots:
    void testAFileIsLoadedOnceForAllItsElements();
    void testEveryElementShowsTheFileAsLastLoaded();
    void testAFileGoneIsTheDefaultForEveryElement();
    void testOnlyElementsShowingAFileAreKeptByIt();
    void testAnElementLeavesAFileInConstantTime();
    void testTurningAnElementDoesNotNeedItsFile();
    void testAnotherFormatNamedSvgIsDrawnFromItsRaster();
    void testTheVariantsLeastRecentlyShownGoPastTheBudget();
    void testAPictureLargerThanTheBudgetIsShown();
    void testAPictureWithoutLabelsIsTheSameInEveryOrientation();
    void testTheEditorsOrientationsOfEveryBundledPictureFitTheBudget();
    void testAStateShowsTheSecondSlot_data();
    void testAStateShowsTheSecondSlot();
    void testAnLedShowsItsInputsAsItRefreshes();
    void testASlotWhosePictureDoesNotLoadShowsItsOwnDefault();
    void testTheTwoThemesPicturesAreAlikeInSizeAndLabels();
    void testOnlyABuiltInPictureWithADarkSiblingIsThemed();
    void testAPreviewIsOfTheThemeAskedFor();
    void testATypesPictureFollowsTheCurrentTheme();
};
