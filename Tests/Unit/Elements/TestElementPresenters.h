// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

/// The registry of presenters, and the body and the label an element gets from its own.
class TestElementPresenters : public QObject
{
    Q_OBJECT

private slots:
    void testTheTypesWithAPresenterAreThoseThatCanBeBuilt();
    void testAnElementIsBuiltWithTheBodyItsPresenterMeasures();
    void testANonFiniteFootprintIsDrawn();
    void testARotarysBodyHoldsItsDialPastASmallPicture();
    void testABodyIsWhatTheInstalledMeasureSays();
    void testBuildingMeasuresOnceMoreThanThePicture();
    void testAProgramWithNoMeasureStopsInADebugBuild();
    /// What that test runs in a process of its own; skipped otherwise.
    void buildWithNoMeasure();
    void testTextDrawsItsHintAsASimpleTextItemDid();
    void testALabelGoesWhereItsTypePutsIt_data();
    void testALabelGoesWhereItsTypePutsIt();
    void testAFootprintsLabelGoesBelowIt();
    void testALabelsBoxIsTheRoomItsTextIsDrawnIn_data();
    void testALabelsBoxIsTheRoomItsTextIsDrawnIn();
    void testALabelsBoxGoesWithItsText();
    void testATextMeasuredBeforeIsNotLaidOutAgain();
    void testTheBoxesKeptTakeNoMoreThanTheirBudget();
    void testATextsBodyGrowsWithItsLabel();
};
