// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Tour/TestTourEngine.h"

#include <QApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFont>
#include <QFrame>
#include <QLabel>
#include <QLayout>
#include <QPushButton>
#include <QResizeEvent>
#include <QScopeGuard>
#include <QSignalSpy>
#include <QTemporaryDir>

#include "App/Core/Settings.h"
#include "App/Core/ThemeManager.h"
#include "App/Tour/TourEngine.h"
#include "App/Tour/TourOverlay.h"
#include "Tests/Common/TestUtils.h"

namespace {

const char *const kTourFixtureId = "test-retranslate-tour";

const char *const kTourFixtureJson = R"({
    "id": "test-retranslate-tour",
    "title": "Test Tour",
    "steps": [
        { "key": "step0", "title": "Title 0", "body": "Body 0" },
        { "key": "step1", "title": "Title 1", "body": "Body 1" }
    ]
})";

QString writeTourFixture(const QTemporaryDir &dir)
{
    QString path = dir.filePath("tour.json");
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        return {};
    }
    file.write(kTourFixtureJson);
    return path;
}

QString writeJsonFile(const QTemporaryDir &dir, const QString &name, const char *contents)
{
    QString path = dir.filePath(name);
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        return {};
    }
    file.write(contents);
    return path;
}

} // namespace

void TestTourEngine::init()
{
    Settings::setTourProgress(QLatin1String(kTourFixtureId), 0);
}

void TestTourEngine::testRetranslateBeforeLoadIsNoOp()
{
    TourEngine engine;
    QSignalSpy retranslatedSpy(&engine, &TourEngine::retranslated);

    engine.retranslate();

    QVERIFY(!engine.isActive());
    QCOMPARE(retranslatedSpy.count(), 0);
}

void TestTourEngine::testRetranslateWhileInactiveIsNoOp()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = writeTourFixture(dir);

    TourEngine engine;
    QVERIFY(engine.loadFromResource(path));
    QVERIFY(!engine.isActive()); // loadFromResource() alone never activates the engine

    QSignalSpy retranslatedSpy(&engine, &TourEngine::retranslated);
    engine.retranslate();

    QVERIFY(!engine.isActive());
    QCOMPARE(retranslatedSpy.count(), 0);
}

void TestTourEngine::testRetranslatePreservesProgressAndData()
{
    const QString originalLang = Settings::language();
    Settings::setLanguage("en");
    Settings::setTourProgress(QLatin1String(kTourFixtureId), 0);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = writeTourFixture(dir);

    TourEngine engine;
    QVERIFY(engine.loadFromResource(path));
    engine.start();
    engine.advanceStep();

    QCOMPARE(engine.currentStep(), 1);
    QVERIFY(engine.isActive());

    engine.retranslate();

    QCOMPARE(engine.currentStep(), 1);
    QVERIFY(engine.isActive());
    QCOMPARE(engine.tourTitle(), QStringLiteral("Test Tour"));
    QCOMPARE(engine.currentStepData().title, QStringLiteral("Title 1"));
    QCOMPARE(engine.currentStepData().body, QStringLiteral("Body 1"));

    Settings::setLanguage(originalLang);
}

void TestTourEngine::testRetranslateEmitsRetranslatedOnly()
{
    const QString originalLang = Settings::language();
    Settings::setLanguage("en");
    Settings::setTourProgress(QLatin1String(kTourFixtureId), 0);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = writeTourFixture(dir);

    TourEngine engine;
    QVERIFY(engine.loadFromResource(path));
    engine.start();

    QSignalSpy retranslatedSpy(&engine, &TourEngine::retranslated);
    QSignalSpy stepChangedSpy(&engine, &TourEngine::stepChanged);

    engine.retranslate();

    QCOMPARE(retranslatedSpy.count(), 1);
    QCOMPARE(stepChangedSpy.count(), 0);

    Settings::setLanguage(originalLang);
}

void TestTourEngine::testOverlayFontScalesWithApplicationFont()
{
    const QFont originalFont = QApplication::font();

    QFont smallFont = originalFont;
    smallFont.setPointSize(8);
    QApplication::setFont(smallFont);
    const int smallPx = TourOverlay::scaledFontPx(13);

    QFont largeFont = originalFont;
    largeFont.setPointSize(24);
    QApplication::setFont(largeFont);
    const int largePx = TourOverlay::scaledFontPx(13);

    QApplication::setFont(originalFont);

    QVERIFY2(largePx > smallPx, "scaledFontPx must grow with the application's font size, "
                                "so the tour overlay's text respects an OS/Qt font-scale setting");
}

void TestTourEngine::testStartWithoutLoadIsNoOp()
{
    TourEngine engine;
    QSignalSpy stepChangedSpy(&engine, &TourEngine::stepChanged);

    engine.start();

    QVERIFY(!engine.isActive());
    QCOMPARE(stepChangedSpy.count(), 0);
}

void TestTourEngine::testAdvanceStepWhileInactiveIsNoOp()
{
    TourEngine engine;
    QSignalSpy stepChangedSpy(&engine, &TourEngine::stepChanged);
    QSignalSpy completedSpy(&engine, &TourEngine::tourCompleted);

    engine.advanceStep();

    QCOMPARE(engine.currentStep(), 0);
    QCOMPARE(stepChangedSpy.count(), 0);
    QCOMPARE(completedSpy.count(), 0);
}

void TestTourEngine::testStopWhileActiveEmitsAndDeactivates()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = writeTourFixture(dir);

    TourEngine engine;
    QVERIFY(engine.loadFromResource(path));
    engine.start();
    QVERIFY(engine.isActive());

    QSignalSpy stoppedSpy(&engine, &TourEngine::tourStopped);
    engine.stop();

    QVERIFY(!engine.isActive());
    QCOMPARE(stoppedSpy.count(), 1);
}

void TestTourEngine::testStopWhileInactiveIsNoOp()
{
    TourEngine engine;
    QSignalSpy stoppedSpy(&engine, &TourEngine::tourStopped);

    engine.stop();

    QCOMPARE(stoppedSpy.count(), 0);
}

void TestTourEngine::testGoToPreviousStepMovesBackAndPersists()
{
    Settings::setTourProgress(QLatin1String(kTourFixtureId), 0);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = writeTourFixture(dir);

    TourEngine engine;
    QVERIFY(engine.loadFromResource(path));
    engine.start();
    engine.advanceStep();
    QCOMPARE(engine.currentStep(), 1);

    QSignalSpy stepChangedSpy(&engine, &TourEngine::stepChanged);
    engine.goToPreviousStep();

    QCOMPARE(engine.currentStep(), 0);
    QCOMPARE(stepChangedSpy.count(), 1);
    QCOMPARE(Settings::tourProgress(QLatin1String(kTourFixtureId)), 0);
}

void TestTourEngine::testGoToPreviousStepAtFirstStepIsNoOp()
{
    // start() seeds currentStep() from the persisted Settings::tourProgress -- reset it
    // explicitly rather than relying on a preceding test having left it at 0.
    Settings::setTourProgress(QLatin1String(kTourFixtureId), 0);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = writeTourFixture(dir);

    TourEngine engine;
    QVERIFY(engine.loadFromResource(path));
    engine.start();

    QSignalSpy stepChangedSpy(&engine, &TourEngine::stepChanged);
    engine.goToPreviousStep();

    QCOMPARE(engine.currentStep(), 0);
    QCOMPARE(stepChangedSpy.count(), 0);
}

void TestTourEngine::testGoToPreviousStepWhileInactiveIsNoOp()
{
    TourEngine engine;
    QSignalSpy stepChangedSpy(&engine, &TourEngine::stepChanged);

    engine.goToPreviousStep();

    QCOMPARE(stepChangedSpy.count(), 0);
}

void TestTourEngine::testAdvanceStepReachesEndMarksCompletedAndEmits()
{
    // Reaching the last step's advance() call must mark the tour completed -- never exercised
    // before (the existing fixture-based tests only ever advance partway through).
    const char *const tourJson = R"({
        "id": "single-step-tour",
        "title": "Single Step",
        "steps": [ { "key": "only", "title": "Just look", "body": "Body" } ]
    })";
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = writeJsonFile(dir, "single_step.json", tourJson);

    const QString tourId = QStringLiteral("single-step-tour");
    Settings::setTourProgress(tourId, 0);
    QStringList completed = Settings::completedTours();
    completed.removeAll(tourId);
    Settings::setCompletedTours(completed);

    TourEngine engine;
    QVERIFY(engine.loadFromResource(path));
    engine.start();

    QSignalSpy completedSpy(&engine, &TourEngine::tourCompleted);
    QSignalSpy stepChangedSpy(&engine, &TourEngine::stepChanged);
    engine.advanceStep();

    QCOMPARE(completedSpy.count(), 1);
    QCOMPARE(stepChangedSpy.count(), 0); // reachedEnd path, not the advanced path
    QVERIFY(!engine.isActive());
    QVERIFY(Settings::completedTours().contains(tourId));
    QCOMPARE(Settings::tourProgress(tourId), 0);
}

void TestTourEngine::testLoadFromResourceMissingFileFails()
{
    TourEngine engine;
    QVERIFY(!engine.loadFromResource("/nonexistent/path/to/tour.json"));
    QVERIFY(!engine.isActive());
}

void TestTourEngine::testLoadFromResourceInvalidJsonFails()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = writeJsonFile(dir, "garbage.json", "this is not valid JSON {{{");

    TourEngine engine;
    QVERIFY(!engine.loadFromResource(path));
}

void TestTourEngine::testLoadFromResourceMissingIdOrTitleFails_data()
{
    QTest::addColumn<QString>("jsonText");
    QTest::addColumn<QString>("fileName");

    QTest::newRow("missing id") << QStringLiteral(R"({
        "title": "No Id Here",
        "steps": [ { "title": "x", "body": "y" } ]
    })") << QStringLiteral("no_id.json");

    QTest::newRow("missing title") << QStringLiteral(R"({
        "id": "no-title-here",
        "steps": [ { "title": "x", "body": "y" } ]
    })") << QStringLiteral("no_title.json");
}

void TestTourEngine::testLoadFromResourceMissingIdOrTitleFails()
{
    QFETCH(QString, jsonText);
    QFETCH(QString, fileName);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = writeJsonFile(dir, fileName, jsonText.toUtf8().constData());

    TourEngine engine;
    QVERIFY(!engine.loadFromResource(path));
}

void TestTourEngine::testLoadFromResourceEmptyStepsArrayFails()
{
    const char *const tourJson = R"({
        "id": "empty-steps",
        "title": "Empty",
        "steps": []
    })";
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = writeJsonFile(dir, "empty_steps.json", tourJson);

    TourEngine engine;
    QVERIFY(!engine.loadFromResource(path));
}

void TestTourEngine::testStepWithoutKeyUsesRawTitleAndBodyDirectly()
{
    // Without a "key", fillTourStepFields() must use the raw JSON text directly rather than
    // looking it up in the (empty, for this made-up id) translation catalog.
    const char *const tourJson = R"({
        "id": "no-key-tour",
        "title": "No Key",
        "steps": [ { "title": "Raw title text", "body": "Raw body text" } ]
    })";
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = writeJsonFile(dir, "no_key.json", tourJson);

    TourEngine engine;
    QVERIFY(engine.loadFromResource(path));
    QCOMPARE(engine.totalSteps(), 1);
    QCOMPARE(engine.currentStepData().title, QStringLiteral("Raw title text"));
    QCOMPARE(engine.currentStepData().body, QStringLiteral("Raw body text"));
}

void TestTourEngine::testStepTargetAndClickFieldsParsedFromJson()
{
    // fillTourStepFields() also reads "target" (a spotlight-target key) and "click" (a list of
    // widget/action IDs to activate on step enter) -- exercise both through a real
    // loadFromResource() call rather than only the title/body fields.
    const char *const tourJson = R"({
        "id": "target-click-tour",
        "title": "Target Click",
        "steps": [ { "title": "x", "body": "y", "target": "canvas", "click": ["fileMenu", "newAction"] } ]
    })";
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = writeJsonFile(dir, "target_click.json", tourJson);

    TourEngine engine;
    QVERIFY(engine.loadFromResource(path));
    QCOMPARE(engine.currentStepData().target, QStringLiteral("canvas"));
    QCOMPARE(engine.currentStepData().click, QStringList({"fileMenu", "newAction"}));
}

void TestTourEngine::testCurrentStepDataBeforeLoadReturnsEmptyStep()
{
    TourEngine engine;
    const TourStep &step = engine.currentStepData();

    QVERIFY(step.title.isEmpty());
    QVERIFY(step.body.isEmpty());
    QVERIFY(step.target.isEmpty());
}

void TestTourEngine::testRetranslateReloadFailureDeactivatesEngine()
{
    // If the underlying resource becomes unreadable between load and a later retranslate()
    // (e.g. a user-writable custom tour file deleted mid-session), loadFromResource()'s own
    // unconditional state reset at entry leaves the engine deactivated even though
    // retranslate() itself just returns false.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = writeTourFixture(dir);

    TourEngine engine;
    QVERIFY(engine.loadFromResource(path));
    engine.start();
    QVERIFY(engine.isActive());

    QVERIFY(QFile::remove(path));

    QSignalSpy retranslatedSpy(&engine, &TourEngine::retranslated);
    engine.retranslate();

    QCOMPARE(retranslatedSpy.count(), 0);
    QVERIFY(!engine.isActive());
}

void TestTourEngine::testOverlayConstructionBuildsUiWidgets()
{
    TourEngine engine;
    TourOverlay overlay(&engine);

    QVERIFY(overlay.m_callout != nullptr);
    QVERIFY(overlay.m_stepCounter != nullptr);
    QVERIFY(overlay.m_titleLabel != nullptr);
    QVERIFY(overlay.m_bodyLabel != nullptr);
    QVERIFY(overlay.m_prevButton != nullptr);
    QVERIFY(overlay.m_nextButton != nullptr);
    QVERIFY(overlay.m_closeButton != nullptr);
    QCOMPARE(overlay.m_callout->width(), 360);
}

void TestTourEngine::testOverlayAppliesThemeReactsToThemeChange()
{
    TourEngine engine;
    TourOverlay overlay(&engine);

    ThemeManager::setTheme(Theme::Light);
    const QColor lightDim = overlay.m_dimColor;
    const QColor lightSpotlight = overlay.m_spotlightColor;

    ThemeManager::setTheme(Theme::Dark);
    const QColor darkDim = overlay.m_dimColor;
    const QColor darkSpotlight = overlay.m_spotlightColor;

    QVERIFY2(lightDim != darkDim, "applyTheme() must pick different dim colors for light vs dark");
    QVERIFY2(lightSpotlight != darkSpotlight, "applyTheme() must pick different spotlight colors for light vs dark");

    ThemeManager::setTheme(Theme::Light);
}

void TestTourEngine::testOverlayOnStepChangedUpdatesLabelsAndButtons()
{
    TourEngine engine;
    TourOverlay overlay(&engine);

    TourStep step;
    step.title = QStringLiteral("Step Title");
    step.body = QStringLiteral("Step body text");

    overlay.onStepChanged(0, 2, step);

    QCOMPARE(overlay.m_titleLabel->text(), QStringLiteral("Step Title"));
    QCOMPARE(overlay.m_bodyLabel->text(), QStringLiteral("Step body text"));
    QVERIFY(!overlay.m_prevButton->isEnabled()); // step 0
}

void TestTourEngine::testOverlayOnStepChangedEnablesPrevAfterFirstStep()
{
    TourEngine engine;
    TourOverlay overlay(&engine);

    TourStep step;
    overlay.onStepChanged(1, 3, step);

    QVERIFY(overlay.m_prevButton->isEnabled());
}

void TestTourEngine::testOverlayOnStepChangedLastStepShowsFinish()
{
    TourEngine engine;
    TourOverlay overlay(&engine);

    TourStep step;
    overlay.onStepChanged(2, 3, step); // step == total - 1

    QCOMPARE(overlay.m_nextButton->text(), QStringLiteral("Finish"));
}

void TestTourEngine::testOverlayOnStepChangedSkipsResolverForEmptyOrNoneTarget()
{
    TourEngine engine;
    TourOverlay overlay(&engine);

    bool resolverCalled = false;
    overlay.setTargetResolver([&](const QString &) {
        resolverCalled = true;
        return QRect(0, 0, 10, 10);
    });

    TourStep emptyTargetStep;
    overlay.onStepChanged(0, 1, emptyTargetStep);
    QVERIFY2(!resolverCalled, "An empty target must not call the resolver");
    QVERIFY(overlay.m_highlightRect.isEmpty());

    TourStep noneTargetStep;
    noneTargetStep.target = QStringLiteral("none");
    overlay.onStepChanged(0, 1, noneTargetStep);
    QVERIFY2(!resolverCalled, "A \"none\" target must not call the resolver either");
    QVERIFY(overlay.m_highlightRect.isEmpty());
}

void TestTourEngine::testOverlayOnStepChangedResolvesHighlightRectForRealTarget()
{
    TourEngine engine;
    TourOverlay overlay(&engine);

    const QRect resolved(15, 25, 100, 40);
    overlay.setTargetResolver([&](const QString &targetId) {
        Q_UNUSED(targetId);
        return resolved;
    });

    TourStep step;
    step.target = QStringLiteral("some-widget");
    overlay.onStepChanged(0, 1, step);

    QCOMPARE(overlay.m_highlightRect, resolved);
    QCOMPARE(overlay.m_currentTarget, QStringLiteral("some-widget"));
}

void TestTourEngine::testOverlayOnRetranslatedUpdatesLabelsAndButtons()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = writeTourFixture(dir);

    TourEngine engine;
    QVERIFY(engine.loadFromResource(path));
    engine.start();

    TourOverlay overlay(&engine);
    overlay.onRetranslated();

    QCOMPARE(overlay.m_titleLabel->text(), engine.currentStepData().title);
    QCOMPARE(overlay.m_bodyLabel->text(), engine.currentStepData().body);
    QCOMPARE(overlay.m_stepCounter->text(), QStringLiteral("Step 1 of 2"));
}

void TestTourEngine::testOverlayOnTourFinishedHidesAndEmitsCloseRequested()
{
    TourEngine engine;
    TourOverlay overlay(&engine);
    overlay.show();

    QSignalSpy closeSpy(&overlay, &TourOverlay::closeRequested);
    overlay.onTourFinished();

    QVERIFY(overlay.isHidden());
    QCOMPARE(closeSpy.count(), 1);
}

void TestTourEngine::testOverlaySetParentWindowReparentsAndResizes()
{
    // parentA/parentB must be declared (and so destroyed, in reverse order) before overlay:
    // once reparented to parentB, Qt's ownership tree makes parentB responsible for deleting
    // overlay, so overlay must be destructed first at scope exit -- otherwise parentB's
    // destructor tries to delete an already-destructed stack object.
    TourEngine engine;
    QWidget parentA;
    parentA.resize(400, 300);
    QWidget parentB;
    parentB.resize(600, 500);

    TourOverlay overlay(&engine, &parentA);
    QCOMPARE(overlay.size(), parentA.size());

    overlay.setParentWindow(&parentB);

    QCOMPARE(overlay.parentWidget(), &parentB);
    QCOMPARE(overlay.size(), parentB.size());

    // The old parent's filter must really be uninstalled: resizing it must not resize the
    // overlay (now reparented) any more.
    parentA.resize(100, 100);
    QCOMPARE(overlay.size(), parentB.size());
}

void TestTourEngine::testOverlayEventFilterResizesOnParentResize()
{
    TourEngine engine;
    QWidget parent;
    parent.resize(400, 300);
    TourOverlay overlay(&engine, &parent);

    QResizeEvent event(QSize(500, 350), parent.size());
    parent.resize(500, 350);
    QApplication::sendEvent(&parent, &event);

    QCOMPARE(overlay.size(), QSize(500, 350));
}

void TestTourEngine::testOverlayPrevButtonCallsGoToPreviousStep()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = writeTourFixture(dir);

    TourEngine engine;
    QVERIFY(engine.loadFromResource(path));
    engine.start();
    engine.advanceStep();
    QCOMPARE(engine.currentStep(), 1);

    TourOverlay overlay(&engine);
    overlay.m_prevButton->click();

    QCOMPARE(engine.currentStep(), 0);
}

void TestTourEngine::testOverlayNextButtonCallsAdvanceStep()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = writeTourFixture(dir);

    TourEngine engine;
    QVERIFY(engine.loadFromResource(path));
    engine.start();

    TourOverlay overlay(&engine);
    overlay.m_nextButton->click();

    QCOMPARE(engine.currentStep(), 1);
}

void TestTourEngine::testOverlayCloseButtonEmitsCloseRequested()
{
    TourEngine engine;
    TourOverlay overlay(&engine);

    QSignalSpy closeSpy(&overlay, &TourOverlay::closeRequested);
    overlay.m_closeButton->click();

    QCOMPARE(closeSpy.count(), 1);
}

void TestTourEngine::testRepositionCalloutCentersWhenNoHighlight()
{
    TourEngine engine;
    TourOverlay overlay(&engine);
    overlay.resize(400, 300);

    TourStep step; // no target -- m_highlightRect stays empty
    overlay.onStepChanged(0, 1, step);

    const int expectedX = (overlay.width() - overlay.m_callout->width()) / 2;
    const int expectedY = (overlay.height() - overlay.m_callout->height()) / 2;
    QCOMPARE(overlay.m_callout->pos(), QPoint(expectedX, expectedY));
}

void TestTourEngine::testRepositionCalloutPositionsBelowSpotlight()
{
    TourEngine engine;
    TourOverlay overlay(&engine);
    overlay.resize(800, 600);

    // A small spotlight near the top, with plenty of room below for the callout.
    overlay.setTargetResolver([](const QString &) { return QRect(100, 50, 40, 40); });
    TourStep step;
    step.target = QStringLiteral("top-widget");
    overlay.onStepChanged(0, 1, step);

    QVERIFY2(overlay.m_callout->y() > 50 + 40, "The callout must be positioned below the spotlight");
}

void TestTourEngine::testRepositionCalloutPositionsAboveWhenNoRoomBelow()
{
    TourEngine engine;
    TourOverlay overlay(&engine);
    overlay.resize(800, 600);

    // A spotlight near the bottom of the overlay leaves no room below for the callout.
    overlay.setTargetResolver([](const QString &) { return QRect(100, 560, 40, 30); });
    TourStep step;
    step.target = QStringLiteral("bottom-widget");
    overlay.onStepChanged(0, 1, step);

    QVERIFY2(overlay.m_callout->y() + overlay.m_callout->height() <= 560,
              "The callout must be positioned above the spotlight when there's no room below");
}

void TestTourEngine::testRepositionCalloutCentersRightWhenNoRoomAboveOrBelow()
{
    TourEngine engine;
    TourOverlay overlay(&engine);
    // A spotlight spanning the whole overlay height leaves no room either above or below it,
    // regardless of the overlay's own size -- keep the overlay tall enough that the callout
    // itself still fits (qBound(pad, cy, oh - ch - pad) would assert otherwise).
    overlay.resize(800, 600);

    overlay.setTargetResolver([](const QString &) { return QRect(50, 0, 40, 600); });
    TourStep step;
    step.target = QStringLiteral("full-height-widget");
    overlay.onStepChanged(0, 1, step);

    // Vertically centered, shifted to the right of (or left of, if that doesn't fit either)
    // the spotlight rather than above/below it.
    const int expectedY = (overlay.height() - overlay.m_callout->height()) / 2;
    QCOMPARE(overlay.m_callout->y(), expectedY);
    QVERIFY2(overlay.m_callout->x() > 90,
              "The callout must be shifted to the right of the spotlight (right edge at x=90)");
}

void TestTourEngine::testPaintEventDrawsWithoutHighlight()
{
    TourEngine engine;
    TourOverlay overlay(&engine);
    overlay.resize(400, 300);

    const QPixmap pixmap = overlay.grab();
    QVERIFY2(TestUtils::pixmapHasInk(pixmap), "paintEvent() must dim the whole overlay even with no highlight");
}

void TestTourEngine::testPaintEventReResolvesHighlightRectFromResolver()
{
    TourEngine engine;
    TourOverlay overlay(&engine);
    overlay.resize(400, 300);

    QRect resolvedRect(10, 10, 50, 50);
    overlay.setTargetResolver([&](const QString &) { return resolvedRect; });

    TourStep step;
    step.target = QStringLiteral("widget-a");
    overlay.onStepChanged(0, 1, step);
    QCOMPARE(overlay.m_highlightRect, resolvedRect);

    // Simulate the spotlighted widget having moved since onStepChanged() last resolved it --
    // paintEvent() must re-resolve and reposition the callout to match.
    resolvedRect = QRect(20, 20, 60, 60);
    const QPixmap pixmap = overlay.grab();

    QCOMPARE(overlay.m_highlightRect, resolvedRect);
    QVERIFY2(TestUtils::pixmapHasInk(pixmap), "paintEvent() must draw a visible spotlight outline");
}

void TestTourEngine::testCircuitIsLookedForNextToTheTour()
{
    // The same file as an example, so this also shows which one comes first
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    QVERIFY(QDir(dir.path()).mkpath("welcome"));
    QVERIFY(!writeJsonFile(dir, "welcome/welcome.panda", "").isEmpty());
    const QString path = writeJsonFile(dir, "with_circuit.json", R"({
        "id": "with-circuit", "title": "T", "circuit": "welcome/welcome.panda", "steps": [ { "title": "x" } ]
    })");

    TourEngine engine;
    QVERIFY(engine.loadFromResource(path));
    QCOMPARE(engine.circuitPath(), dir.filePath("welcome/welcome.panda"));
}

void TestTourEngine::testCircuitIsLookedForAmongTheExamples()
{
    const QString previousDir = QDir::currentPath();
    const auto restoreDir = qScopeGuard([&previousDir] { QDir::setCurrent(previousDir); });
    QVERIFY(QDir::setCurrent(TestUtils::examplesDir() + ".."));

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = writeJsonFile(dir, "with_example.json", R"({
        "id": "with-example", "title": "T", "circuit": "welcome/welcome.panda", "steps": [ { "title": "x" } ]
    })");

    TourEngine engine;
    QVERIFY(engine.loadFromResource(path));
    QCOMPARE(QFileInfo(engine.circuitPath()).canonicalFilePath(),
             QFileInfo(TestUtils::examplesDir() + "welcome/welcome.panda").canonicalFilePath());

    // A file that isn't anywhere still has a path, for the error message
    const QString missingPath = writeJsonFile(dir, "with_missing.json", R"({
        "id": "with-missing", "title": "T", "circuit": "missing.panda", "steps": [ { "title": "x" } ]
    })");
    QVERIFY(engine.loadFromResource(missingPath));
    QVERIFY(engine.circuitPath().endsWith("missing.panda"));
    QVERIFY(!QFileInfo::exists(engine.circuitPath()));
}

void TestTourEngine::testTourWithoutACircuitHasNoCircuitPath()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    TourEngine engine;
    QVERIFY(engine.loadFromResource(writeJsonFile(dir, "with_circuit.json", R"({
        "id": "with-circuit", "title": "T", "circuit": "some.panda", "steps": [ { "title": "x" } ]
    })")));
    QVERIFY(!engine.circuitPath().isEmpty());

    // The one of the previous tour must not stay
    QVERIFY(engine.loadFromResource(writeTourFixture(dir)));
    QVERIFY(engine.circuitPath().isEmpty());
}

void TestTourEngine::testNextStepDataIsEmptyAfterTheLastStep()
{
    Settings::setTourProgress(QLatin1String(kTourFixtureId), 0);
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    TourEngine engine;
    QVERIFY(engine.loadFromResource(writeTourFixture(dir)));
    engine.start();
    QCOMPARE(engine.nextStepData().title, QStringLiteral("Title 1"));

    engine.advanceStep();
    QVERIFY(engine.nextStepData().title.isEmpty());
}

void TestTourEngine::testCalloutGoesToTheLeftWhenThereIsNoRoomElsewhere()
{
    TourEngine engine;
    TourOverlay overlay(&engine);
    overlay.resize(800, 600);

    overlay.setTargetResolver([](const QString &) { return QRect(500, 0, 300, 600); });
    TourStep step;
    step.target = QStringLiteral("right-side");
    overlay.onStepChanged(0, 1, step);

    QVERIFY(!overlay.m_callout->geometry().intersects(overlay.m_highlightRect));
    QVERIFY(overlay.m_callout->geometry().right() < 500);
}

void TestTourEngine::testCalloutCoversOnlyACornerOfALargeTarget()
{
    TourEngine engine;
    TourOverlay overlay(&engine);
    overlay.resize(886, 765);

    // The canvas in the window of a first start: the parts are on its left, but aren't wide enough
    overlay.setTargetResolver([](const QString &) { return QRect(310, 130, 540, 590); });
    TourStep step;
    step.title = QStringLiteral("Title");
    step.body = QStringLiteral("A text that doesn't fit in only one line, as those of most steps. ").repeated(3);
    step.target = QStringLiteral("canvas");
    overlay.onStepChanged(0, 1, step);

    const QRect callout = overlay.m_callout->geometry();
    QVERIFY(overlay.rect().contains(callout));
    QVERIFY2(callout.right() < 310 + 540 / 4, "Most of it must be over the parts");
    QVERIFY2(callout.top() > overlay.height() / 2, "It must be at the bottom");

    // The same for a language that is read from right to left
    overlay.setTargetResolver([](const QString &) { return QRect(36, 130, 540, 590); });
    overlay.refreshTarget();
    QVERIFY2(overlay.m_callout->geometry().left() > 36 + 540 * 3 / 4, "Most of it must be over the parts");
}

void TestTourEngine::testCalloutFitsItsTexts()
{
    TourEngine engine;
    TourOverlay overlay(&engine);
    overlay.resize(800, 600);
    overlay.show(); // Hidden widgets are laid out later

    TourStep step;
    step.title = QStringLiteral("Title");
    step.body = QStringLiteral("One line");
    overlay.onStepChanged(0, 2, step);
    const int small = overlay.m_callout->height();

    step.body = QStringLiteral("A text that doesn't fit in only one line, as those of most steps. ").repeated(3);
    overlay.onStepChanged(1, 2, step);
    QVERIFY(overlay.m_callout->height() > small);
    QCOMPARE(overlay.m_callout->width(), 360);

    // Every label has the height that it needs, and nothing more
    for (const auto *label : {overlay.m_titleLabel, overlay.m_bodyLabel}) {
        QCOMPARE(label->height(), label->heightForWidth(label->width()));
    }

    step.body = QStringLiteral("One line");
    overlay.onStepChanged(0, 2, step);
    QCOMPARE(overlay.m_callout->height(), small);

    // Even without texts the buttons must be there
    overlay.onStepChanged(0, 2, TourStep());
    QCOMPARE(overlay.m_nextButton->height(), overlay.m_nextButton->sizeHint().height());
}

void TestTourEngine::testMouseGoesThroughTheSpotlightOnly()
{
    TourEngine engine;
    QWidget window;
    window.resize(800, 600);
    auto *target = new QPushButton(&window);
    target->setGeometry(100, 50, 200, 40);
    auto *other = new QPushButton(&window);
    other->setGeometry(100, 500, 200, 40);

    auto *overlay = new TourOverlay(&engine, &window);
    overlay->setTargetResolver([target](const QString &) { return target->geometry(); });
    window.show();
    overlay->show();

    // Without a target nothing can be clicked, as in the first step of a tour
    TourStep step;
    overlay->onStepChanged(0, 2, step);
    QCOMPARE(window.childAt(target->geometry().center()), overlay);

    step.target = QStringLiteral("target");
    overlay->onStepChanged(1, 2, step);
    QCOMPARE(window.childAt(target->geometry().center()), target);
    QCOMPARE(window.childAt(other->geometry().center()), overlay);
    QCOMPARE(window.childAt(overlay->m_nextButton->mapTo(&window, overlay->m_nextButton->rect().center())), overlay->m_nextButton);

    // The callout can be clicked even when it is over the target
    target->setGeometry(window.rect());
    overlay->refreshTarget();
    QCOMPARE(window.childAt(QPoint(400, 20)), target);
    QCOMPARE(window.childAt(overlay->m_nextButton->mapTo(&window, overlay->m_nextButton->rect().center())), overlay->m_nextButton);
}

void TestTourEngine::testMouseHoleFollowsTheTarget()
{
    TourEngine engine;
    QWidget window;
    window.resize(800, 600);
    auto *target = new QPushButton(&window);
    target->setGeometry(100, 50, 200, 40);

    auto *overlay = new TourOverlay(&engine, &window);
    overlay->setTargetResolver([target](const QString &) { return target->geometry(); });
    window.show();
    overlay->show();
    TourStep step;
    step.target = QStringLiteral("target");
    overlay->onStepChanged(0, 1, step);

    // Something else in the window moved it, and only the next paint can notice that
    target->move(400, 90);
    overlay->grab();
    QCoreApplication::processEvents();
    QCOMPARE(window.childAt(target->geometry().center()), target);
    QCOMPARE(window.childAt(QPoint(110, 60)), overlay);
}
