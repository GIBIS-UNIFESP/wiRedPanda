// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>
#include <QTest>

class TestGraphicsView : public QObject
{
    Q_OBJECT

private slots:

    void testZoomMinimumLimit();
    void testZoomMaximumLimit();
    void testResetZoom();
    void testZoomToFit();
    void testZoomToFitCentresTheTarget_data();
    void testZoomToFitCentresTheTarget();
    void testFastMode();
    void testDragModeToggle();
    void testAccessibleNameSet(); // #14 accessibility sweep
};
