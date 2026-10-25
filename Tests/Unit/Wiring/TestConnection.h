// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>
#include <QTest>

class TestConnection : public QObject
{
    Q_OBJECT

private slots:

    void testConnectionPathUpdate();
    void testConnectionHoverEffect();
    void testConnectionSelection();
    void testConnectionDestruction();
    void testConnectionStatusPenTracksColorAndWidth();
    void testShapeFollowsPathAndPenWidth();
    void testAngleReturnsZeroWithoutBothPorts();
    void testPaintDisablesAntialiasingWhenSceneWireAaDisabled();
    void testPaintDrawsHighlightHalo();
    void testSceneEventSwallowsCtrlClick();
    void testPortAttachConnectionIgnoresNull();
    void testPortConstGraphicElementAccessor();
    void testAttachAndDetachLeaveSiblingWiresAlone();
    void testSettingThePortsPlacesTheWire();
    void testAPictureOfAnotherSizeReroutesTheWiresOfARotatedElement();
};
