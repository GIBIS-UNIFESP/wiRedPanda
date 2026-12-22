// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>
#include <QTest>

class TestSceneDropHandler : public QObject
{
    Q_OBJECT

private slots:

    void testIsSupportedDropFormatRecognizesAllFourMimeTypes();
    void testIsSupportedDropFormatRejectsUnrecognizedMimeType();
    void testHandleCloneDragClonesSelectionAtOffsetPosition();
    void testHandleCloneDragAcceptsLegacyMimeFormat();
    void testHandleNewElementDropAddsElementAtScenePosition();
    void testAddFromMimeDataAddsElementAtGivenScenePos();
    void testAddFromMimeDataKeepsDefaultPositionWhenScenePosOmitted();
    void testAddFromMimeDataThatDoesNotReadReclaimsTheMimeData();

    // What a drop or an add without a drag puts in the scene is in its rect, and the view stays where it was
    void testPaletteDropGrowsTheSceneOverTheElement();
    void testAddWithoutADragGrowsTheSceneOverTheElement();
    void testCloneDropKeepsTheViewStill_data();
    void testCloneDropKeepsTheViewStill();
};
