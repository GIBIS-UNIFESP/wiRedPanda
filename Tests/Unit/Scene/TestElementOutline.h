// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>

/// An element's outline, which leaves out what its body draws beyond itself (a wireless node's indicator): the pointer,
/// the selection, the alignments and whatever frames elements go by the outline, and only the repaint by the bounds.
class TestElementOutline : public QObject
{
    Q_OBJECT

private slots:
    void testOnlyTheBoundsHoldTheIndicator_data();
    void testOnlyTheBoundsHoldTheIndicator();
    void testThePointerAndTheRubberBandPassOverTheIndicator_data();
    void testThePointerAndTheRubberBandPassOverTheIndicator();
    void testAligningLinesUpTheOutlines_data();
    void testAligningLinesUpTheOutlines();
    void testDistributingSpacesTheOutlines_data();
    void testDistributingSpacesTheOutlines();
    void testADragsPictureFramesTheOutline();
    void testTheLabelEditorOpensAtTheOutline();
    void testZoomToFitCentresTheOutline();
};
