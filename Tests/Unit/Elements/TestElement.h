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
    void testALabelIsLaidOutInAScene();
    void testBundledPicturesDrawTheirTextAsOutlines();

    // sceneEvent()'s Ctrl+click swallow (called directly -- see the friend declaration on
    // Element for why a real synthesized QTest mouse press isn't used here)
    void testSceneEventSwallowsCtrlClickPress();

    // ElementColour::previous/next/indexOf's fallback for a name outside the cycle, for an element type
    // without ParamId::Colour (e.g. And)
    void testColourCycleStartsAtWhiteFromANameOutsideIt();
    void testColorNameToIndexUnknownColorDefaultsToZero();

    // isValid()'s propagate-invalid-downstream branch
    void testIsValidPropagatesErrorStatusToConnectedOutputs();

    // Element::offersParam()/setParam() refusing a parameter the type's schema lacks, and the
    // blobName() default, for an element type that doesn't override blobName()
    void testATypeHasNoneOfTheParametersOnlyOthersHave();
    void testBlobNameDefaultsToEmptyForNonIcElement();

    // Mux, Demux and TruthTable draw their bodies in code
    void testBodiesDrawnInCodeOfferNoAppearance();

    // The translated name and help text are read in the language current when asked, not fixed at creation
    void testTheNameFollowsTheLanguage();
    void testSnapToGridKeepsAPositionBeyondIntRange();

    // updatePortsProperties() applies only the port attributes an element sets
    void testPortUpdateKeepsFieldsAttributesLeaveUnset();
    void testEveryPortNameHasItsSource();
};
