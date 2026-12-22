// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

class TestElementAppearance : public QObject
{
    Q_OBJECT

private slots:
    // setAppearanceAt() bounds and fallback behavior
    void testSetAppearanceAtOutOfBoundsIsNoOp();
    void testSetAppearanceAtEmptyFileNameFallsBackToDefault();
    void testSetAppearanceAtCustomFileName();

    // externalFiles()
    void testExternalFilesReflectsCustomAppearance();

    // Rendering a raster (non-SVG) appearance
    void testRenderRasterAppearance();

    // A picture that does not load shows its slot's default
    void testMissingPictureShowsItsSlotsDefault();
    void testUndecodablePictureShowsItsSlotsDefault();

    // A picture of another size moves the centre an orientation turns about
    void testPictureOfAnotherSizeKeepsPortsWhateverTheOrder_data();
    void testPictureOfAnotherSizeKeepsPortsWhateverTheOrder();

    // A custom picture's text is turned upright once, whatever its groups are called
    void testCustomPictureTextInAGroupNamedLabelIsTurnedOnce();

    // orientSvgLabels()/orientedSvgPixmap()/sharedSvgRenderer() failure paths
    void testRotatedMalformedSvgFallsBackToBasePixmap();
    void testRotatedMalformedSvgFallsBackToBasePixmapContent();
};
