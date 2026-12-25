// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>
#include <QTest>

class TestElement : public QObject
{
    Q_OBJECT

private slots:

    void testElementPaintSelection();
    void testElementSaveLoad();
    void testElementSkin();
    void testElementAppearance();
    void testElementHelpTextIsItsName();
    void testElementDoubleClick();
    void testTextElement();
    void testLineElement();
    void testDisplay14Paint();
    void testDisplay16Paint();

    // Regression coverage for the inline double-click rename/edit feature (#7/#38).
    void testInlineDoubleClickRenamesLabelWithUndo();
    void testInlineDoubleClickEscapeCancelsWithoutUndo();
    void testInlineDoubleClickIgnoredWithoutLabel();
    void testTextEmptyStateHintTogglesWithLabelContent();
    void testTextEmptyStateHintFollowsALanguageChange();
    void testLabelFontIsAFamilyThePlatformHas();
    void testALabelsItemHasItsTextOnlyInAScene();
    void testBundledPicturesDrawTheirTextAsOutlines();

    // sceneEvent()'s Ctrl+click swallow (called directly -- see the friend declaration on
    // Element for why a real synthesized QTest mouse press isn't used here)
    void testSceneEventSwallowsCtrlClickPress();

    // The colour cycle's steps and indices, and what a name outside it gives
    void testAColourStepsThroughTheCycleAndANameOutsideItToWhite();

    // isValid()'s propagate-invalid-downstream branch
    void testIsValidPropagatesErrorStatusToConnectedOutputs();

    // Parameters only other types have, and the blobName() default of an element that is no IC
    void testAGateHasNoneOfTheParametersOtherTypesHave();
    void testBlobNameDefaultsToEmptyForNonIcElement();

    // Mux, Demux and TruthTable draw their bodies in code
    void testBodiesDrawnInCodeOfferNoAppearance();

    // The translated name and help text are read in the language current when asked, not fixed at creation
    void testTheNameFollowsTheLanguage();

    // snapToGrid() rounds in floating point
    void testSnapToGridKeepsAPositionBeyondIntRange();

    // updatePortsProperties() applies only the port attributes an element sets
    void testPortUpdateKeepsFieldsAttributesLeaveUnset();
    void testEveryPortNameHasItsSource();
};
