// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Elements/TestIC.h"

#include <algorithm>
#include <limits>
#include <memory>

#include <QEnterEvent>
#include <QFile>
#include <QGraphicsRectItem>
#include <QGraphicsSceneEvent>
#include <QGraphicsSceneMouseEvent>
#include <QImage>
#include <QKeySequence>
#include <QPainter>
#include <QPointF>
#include <QSaveFile>
#include <QSignalSpy>
#include <QStyleOptionGraphicsItem>
#include <QTemporaryDir>
#include <QVersionNumber>

#include "App/Core/Application.h"
#include "App/Core/Common.h"
#include "App/Core/Settings.h"
#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/IC.h"
#include "App/Element/ICPreviewPopup.h"
#include "App/Element/ICRenderer.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/Scene/GraphicsView.h"
#include "App/Scene/ICRegistry.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Versions.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/TestUtils.h"

void TestICUnit::testICLoadFromFile()
{
    // A never-loaded IC's elementType() is trivially IC by construction; this actually
    // loads a real sub-circuit (the established WorkSpace::save() + IC::loadFile() idiom
    // used throughout this file) and checks the load actually took effect.
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());

    WorkSpace subWorkspace;
    CircuitBuilder subBuilder(subWorkspace.scene());
    Element sw{ElementType::InputSwitch};
    Element led{ElementType::Led};
    subBuilder.add(&sw, &led);
    subBuilder.connect(&sw, 0, &led, 0);
    const QString subPath = subDir.path() + "/load_from_file_probe.panda";
    QCOMPARE(subWorkspace.save(subPath), WorkSpace::SaveOutcome::Saved);

    IC ic;
    ic.loadFile(subPath, subDir.path());

    QCOMPARE(ic.elementType(), ElementType::IC);
    QCOMPARE(ic.file(), subPath);
    QCOMPARE(ic.inputSize(), 1);
    QCOMPARE(ic.outputSize(), 1);
}

void TestICUnit::testICPortLabelResolution()
{
    // buildPortLabels() (ICLoader.cpp) composes each boundary port's name from its internal
    // element's label(); verify a real loaded IC actually resolves that label onto the
    // IC's own port name, not just that an unloaded IC has zero ports.
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());

    WorkSpace subWorkspace;
    CircuitBuilder subBuilder(subWorkspace.scene());
    Element sw{ElementType::InputSwitch};
    sw.setLabel("DataIn");
    Element led{ElementType::Led};
    led.setLabel("DataOut");
    subBuilder.add(&sw, &led);
    subBuilder.connect(&sw, 0, &led, 0);
    const QString subPath = subDir.path() + "/port_label_probe.panda";
    QCOMPARE(subWorkspace.save(subPath), WorkSpace::SaveOutcome::Saved);

    IC ic;
    ic.loadFile(subPath, subDir.path());

    QVERIFY(!ic.inputs().isEmpty());
    QVERIFY(!ic.outputs().isEmpty());
    QVERIFY2(ic.inputPort(0)->name().contains("DataIn"), qPrintable(ic.inputPort(0)->name()));
    QVERIFY2(ic.outputPort(0)->name().contains("DataOut"), qPrintable(ic.outputPort(0)->name()));
}

void TestICUnit::testICNestedSaveLoad()
{
    // A genuinely nested sub-circuit: the inner IC (innerPath) is itself embedded as one of
    // the outer sub-circuit's elements, so loading outerPath produces an IC whose own
    // internal elements include another IC. Exercises both halves of "save then load" --
    // ic.save() on the real loaded state, and reloading that same file into a second IC.
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());

    WorkSpace innerWorkspace;
    CircuitBuilder innerBuilder(innerWorkspace.scene());
    Element innerSw{ElementType::InputSwitch};
    Element innerLed{ElementType::Led};
    innerBuilder.add(&innerSw, &innerLed);
    innerBuilder.connect(&innerSw, 0, &innerLed, 0);
    const QString innerPath = subDir.path() + "/nested_inner.panda";
    QCOMPARE(innerWorkspace.save(innerPath), WorkSpace::SaveOutcome::Saved);

    WorkSpace outerWorkspace;
    CircuitBuilder outerBuilder(outerWorkspace.scene());
    Element outerSw{ElementType::InputSwitch};
    auto *innerIc = new IC;
    innerIc->loadFile(innerPath, subDir.path());
    Element outerLed{ElementType::Led};
    outerBuilder.add(&outerSw, innerIc, &outerLed);
    outerBuilder.connect(&outerSw, 0, innerIc, 0);
    outerBuilder.connect(innerIc, 0, &outerLed, 0);
    const QString outerPath = subDir.path() + "/nested_outer.panda";
    QCOMPARE(outerWorkspace.save(outerPath), WorkSpace::SaveOutcome::Saved);

    IC ic;
    ic.loadFile(outerPath, subDir.path());

    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    ic.save(stream, {.purpose = SerializationPurpose::PortableFile});
    QVERIFY(!data.isEmpty());
    QCOMPARE(ic.inputSize(), 1);
    QCOMPARE(ic.outputSize(), 1);

    // Load the same file into a second, independent IC and confirm it reaches the same
    // structural state -- the "load" half of nested save/load was previously unexercised.
    IC ic2;
    ic2.loadFile(outerPath, subDir.path());
    QCOMPARE(ic2.file(), ic.file());
    QCOMPARE(ic2.inputSize(), ic.inputSize());
    QCOMPARE(ic2.outputSize(), ic.outputSize());
}

void TestICUnit::testICInvalidFile()
{
    // A never-loaded IC's file() being empty is trivially true by construction; this
    // actually attempts to load a genuinely nonexistent path and confirms both the throw
    // (ICLoader::loadFile()'s exists()/isFile() guard) and that m_file is left untouched.
    IC ic;
    const QString badPath = QStringLiteral("/no/such/directory/does_not_exist.panda");

    bool threw = false;
    try {
        ic.loadFile(badPath, QString());
    } catch (const std::exception &) {
        threw = true;
    }
    QVERIFY2(threw, "Loading a nonexistent file must throw");
    QVERIFY(ic.file().isEmpty());
}

void TestICUnit::testICPreviewPopupRespectsDisabledSetting()
{
    const bool originalIcPreviewDisabled = Settings::icPreviewDisabled();

    IC ic;
    ICPreviewPopup popup;

    Settings::setIcPreviewDisabled(true);
    popup.showForIC(&ic, QPoint(0, 0));
    QVERIFY(popup.pendingIC() == nullptr);
    QVERIFY(!popup.isShowActiveFor(&ic));

    Settings::setIcPreviewDisabled(false);
    popup.showForIC(&ic, QPoint(0, 0));
    QCOMPARE(popup.pendingIC(), &ic);
    QVERIFY(popup.isShowActiveFor(&ic));

    Settings::setIcPreviewDisabled(originalIcPreviewDisabled);
}

void TestICUnit::testPreviewPopupClampsToScreen()
{
    const QRect screen(0, 0, 1920, 1080);
    const QSize popup(500, 350);

    // Away from any edge: the popup sits just down-right of the cursor.
    QCOMPARE(ICPreviewPopup::clampedPopupPos(QPoint(800, 400), popup, screen), QPoint(816, 416));

    // Cursor in the bottom-right corner — the case the old screenAt(offset) lookup rendered
    // off-screen: the whole popup must still fit within the screen.
    const QPoint atCorner = ICPreviewPopup::clampedPopupPos(QPoint(1915, 1075), popup, screen);
    QVERIFY(screen.contains(atCorner));
    QVERIFY(screen.contains(atCorner + QPoint(popup.width() - 1, popup.height() - 1)));

    // A secondary monitor offset from the origin: clamping respects its geometry, not (0,0).
    const QRect second(1920, 0, 1920, 1080);
    const QPoint onSecond = ICPreviewPopup::clampedPopupPos(QPoint(3835, 500), popup, second);
    QVERIFY(onSecond.x() >= second.left());
    QVERIFY(second.contains(onSecond + QPoint(popup.width() - 1, popup.height() - 1)));
}

void TestICUnit::testDoubleClickOpensSubCircuitNotInlineEditor()
{
    WorkSpace workspace;
    auto *ic = new IC;
    QVERIFY(ic->hasLabel()); // otherwise this test wouldn't distinguish the two code paths
    workspace.scene()->addItem(ic);

    const QSignalSpy openSpy(workspace.scene(), &Scene::icOpenRequested);
    const QSignalSpy cancelSpy(workspace.scene(), &Scene::icPreviewCancelRequested);

    QGraphicsSceneMouseEvent event(QEvent::GraphicsSceneMouseDoubleClick);
    event.setScenePos(ic->mapToScene(ic->boundingRect().center()));
    event.setButton(Qt::LeftButton);
    event.setButtons(Qt::LeftButton);
    QCoreApplication::sendEvent(workspace.scene(), &event);

    QCOMPARE(openSpy.count(), 1);
    QCOMPARE(openSpy.constFirst().constFirst().toInt(), ic->id());
    QCOMPARE(cancelSpy.count(), 1);
    QVERIFY(!TestUtils::inlineLabelEditor(*workspace.scene()));
}

void TestICUnit::testAnICNotYetLoadedTurnsAboutItsSquare()
{
    // A file sets an IC's rotation before the IC loads its circuit. The square it has until then gives it a pivot of
    // the same kind as its footprint will
    const IC ic;
    const QRectF square(0, 0, 64, 64);
    QCOMPARE(ic.body().body, square);
    QCOMPARE(ic.body().centre, square.center());
    QCOMPARE(ic.transformOriginPoint(), square.center());
}

void TestICUnit::testAnICWithPortsOnOneSideTurnsAboutItsFootprint()
{
    // The ports of its other side are not there to balance the footprint, whose centre is then not the square's
    WorkSpace circuit;
    circuit.scene()->addItem(ElementFactory::buildElement(ElementType::InputSwitch));
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("only_an_input.panda");
    QCOMPARE(circuit.save(path), WorkSpace::SaveOutcome::Saved);

    IC ic;
    ic.loadFile(path, dir.path());
    QCOMPARE(ic.inputSize(), 1);
    QCOMPARE(ic.outputSize(), 0);

    const QRectF footprint = ic.renderBodyBounds();
    QVERIFY(footprint.center() != QPointF(32, 32));
    QCOMPARE(ic.body().body, footprint);
    QCOMPARE(ic.body().centre, footprint.center());
    QCOMPARE(ic.transformOriginPoint(), footprint.center());
}

void TestICUnit::testAnICNotYetLoadedIsDrawnAsAPackage()
{
    IC ic;
    QImage drawn(64, 64, QImage::Format_RGB32);
    drawn.fill(Qt::white);
    {
        QPainter painter(&drawn);
        const QStyleOptionGraphicsItem option;
        ic.paint(&painter, &option, nullptr);
    }

    // The package leaves 7 clear at each side for the ports. The two points in it are to the left of the mascot, below
    // the notch and above the shadow
    for (const QPoint &clear : {QPoint(2, 30), QPoint(61, 30)}) {
        QCOMPARE(drawn.pixelColor(clear), QColor(Qt::white));
    }
    for (const QPoint &package : {QPoint(11, 8), QPoint(11, 54)}) {
        QCOMPARE(drawn.pixelColor(package), QColor(126, 126, 126));
    }
}

void TestICUnit::testUnloadedIcSimulationMethodsAreNoOps()
{
    // A freshly-constructed, never-loaded IC has 0 internal elements -- ICSimulation::initialize()/
    // update()/resettle() must all recognize this and return immediately rather than operate on
    // an empty m_sortedInternalElements/m_internalElements.
    IC ic;
    ic.initializeSimulation();
    ic.updateLogic();
    ic.resettleCombinational();

    QCOMPARE(ic.inputSize(), 0);
    QCOMPARE(ic.outputSize(), 0);
}

void TestICUnit::testLoadedIcWithDisconnectedInputIsUnknown()
{
    // Build a tiny real sub-circuit (the established WorkSpace::save() + IC::loadFile()
    // technique) so the loaded IC has genuine internal elements and m_sortedInternalElements is
    // non-empty, then drive it with its own input port left disconnected, exercising
    // ICSimulation::update()'s/resettle()'s "!simUpdateInputsAllowUnknown()" guard.
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());

    WorkSpace subWorkspace;
    CircuitBuilder subBuilder(subWorkspace.scene());
    Element sw{ElementType::InputSwitch};
    Element led{ElementType::Led};
    subBuilder.add(&sw, &led);
    subBuilder.connect(&sw, 0, &led, 0);

    const QString subPath = subDir.path() + "/disconnected_input_probe.panda";
    QCOMPARE(subWorkspace.save(subPath), WorkSpace::SaveOutcome::Saved);

    auto ic = std::make_unique<IC>();
    ic->loadFile(subPath, subDir.path());
    QVERIFY(ic->inputSize() >= 1);
    QVERIFY(ic->outputSize() >= 1);

    // ICLoader derives an input port's default status from its internal boundary element's
    // status *at load time* (Inactive here, since InputSwitch defaults off) -- force it to
    // Unknown directly so the disconnected port genuinely fails simUpdateInputsAllowUnknown(),
    // rather than "successfully" resolving to a definite level nothing actually drove.
    ic->inputPort(0)->setDefaultStatus(Status::Unknown);

    TestUtils::initElm(*ic); // allocate the IC's own sim vectors without connecting its ports
    ic->initializeSimulation();

    ic->updateLogic();
    QCOMPARE(ic->outputValue(0), Status::Unknown);

    ic->resettleCombinational();
    QCOMPARE(ic->outputValue(0), Status::Unknown);
}

void TestICUnit::testGeneratePreviewPixmapWithNonFiniteBoundsIsNoOp()
{
    IC ic;
    auto elm = std::make_unique<Element>(ElementType::And);
    // Not NaN: debug builds of Qt replace it with 0 (QTransform::fromTranslate)
    elm->setPos(std::numeric_limits<qreal>::infinity(), 0);

    QList<QGraphicsItem *> items{elm.get()};
    ICRenderer::generatePreviewPixmap(ic, items);

    QVERIFY2(ic.previewPixmap().isNull(), "a non-finite item bounding rect must reset the preview to null, not abort");
}

void TestICUnit::testGeneratePreviewPixmapWithDegenerateAspectRatioIsEmpty()
{
    // An extremely wide/thin circuit layout scales down to a QSize with one dimension
    // rounding to 0 (empty), which must reset the preview to null rather than construct a
    // degenerate QPixmap.
    IC ic;
    auto elm1 = std::make_unique<Element>(ElementType::And);
    auto elm2 = std::make_unique<Element>(ElementType::And);
    elm1->setPos(0, 0);
    elm2->setPos(100000000, 0);

    QList<QGraphicsItem *> items{elm1.get(), elm2.get()};
    ICRenderer::generatePreviewPixmap(ic, items);

    QVERIFY(ic.previewPixmap().isNull());
}

void TestICUnit::testGeneratePreviewPixmapFitsAnExtentBeyondIntRange()
{
    // An extent past int's range is scaled into the preview before it is converted to whole pixels
    IC ic;
    auto elm1 = std::make_unique<Element>(ElementType::And);
    auto elm2 = std::make_unique<Element>(ElementType::And);
    elm2->setPos(1e12, 1e11);

    QList<QGraphicsItem *> items{elm1.get(), elm2.get()};
    ICRenderer::generatePreviewPixmap(ic, items);

    QCOMPARE(ic.previewPixmap().size(), QSize(ICPreviewPopup::MaxWidth, ICPreviewPopup::MaxWidth / 10));
}

namespace TestICPreviewHelpers {

/// Saves a circuit of a switch, \a middle and an LED to \a path, \a middle wired between them when it has an input and
/// an output. The caller keeps \a middle.
void saveCircuitAround(Element *middle, const QString &path)
{
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());
    Element sw{ElementType::InputSwitch};
    Element led{ElementType::Led};
    builder.add(&sw, middle, &led);
    if ((middle->inputSize() > 0) && (middle->outputSize() > 0)) {
        builder.connect(&sw, 0, middle, 0);
        builder.connect(middle, 0, &led, 0);
    } else {
        builder.connect(&sw, 0, &led, 0);
    }
    const auto outcome = workspace.save(path);
    workspace.scene()->removeItem(middle);
    QCOMPARE(outcome, WorkSpace::SaveOutcome::Saved);
}

} // namespace TestICPreviewHelpers

void TestICUnit::testAPreviewRendersOnlyWhenShown()
{
    // A preview is rendered when the popup first shows it, never by a load: an IC nested in another's circuit is never
    // shown, and a circuit of thousands of instances of one IC would hold a copy for each.
    using TestICPreviewHelpers::saveCircuitAround;
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString innerPath = dir.filePath("preview_inner.panda");
    const QString outerPath = dir.filePath("preview_outer.panda");
    Element gate{ElementType::And};
    saveCircuitAround(&gate, innerPath);
    IC inner;
    inner.loadFile(innerPath, dir.path());
    saveCircuitAround(&inner, outerPath);

    IC ic;
    ic.loadFile(outerPath, dir.path());
    QVERIFY2(ic.previewPixmap().isNull(), "a load renders no preview");

    QList<IC *> nested;
    for (auto *element : ic.internalElements()) {
        if (auto *candidate = qobject_cast<IC *>(element)) {
            nested << candidate;
        }
    }
    QCOMPARE(nested.size(), 1);
    QVERIFY2(nested.constFirst()->previewPixmap().isNull(), "an IC inside the loaded one renders no preview");

    QVERIFY2(!ic.preview().isNull(), "the preview renders when shown");
    QCOMPARE(ic.previewPixmap().cacheKey(), ic.preview().cacheKey());
    QVERIFY2(nested.constFirst()->previewPixmap().isNull(), "a preview renders none for the IC nested in it");

    ic.loadFile(outerPath, dir.path());
    QVERIFY2(ic.previewPixmap().isNull(), "a reload drops the preview of the circuit it replaced");
    QVERIFY(!ic.preview().isNull());
}

void TestICUnit::testAPreviewShowsTheDefaultForAFileThatIsGone_data()
{
    QTest::addColumn<bool>("sound");
    QTest::addColumn<bool>("nested");

    QTest::newRow("picture") << false << false;
    QTest::newRow("picture in a nested IC") << false << true;
    QTest::newRow("sound") << true << false;
    QTest::newRow("sound in a nested IC") << true << true;
}

void TestICUnit::testAPreviewShowsTheDefaultForAFileThatIsGone()
{
    // The preview reads the IC's definition again when shown: a picture or a sound it names that is gone since the
    // load falls back to its default there, at any depth, instead of leaving the IC without a preview
    using TestICPreviewHelpers::saveCircuitAround;
    QFETCH(bool, sound);
    QFETCH(bool, nested);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString named = dir.filePath(sound ? "custom.wav" : "custom.png");
    const QString innerPath = dir.filePath("inner.panda");
    if (sound) {
        QFile file(named);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("not a real sound");
        file.close();
        Element box{ElementType::AudioBox};
        box.setParam(ParamId::AudioFile, named);
        saveCircuitAround(&box, innerPath);
    } else {
        QImage red(64, 64, QImage::Format_ARGB32);
        red.fill(Qt::red);
        QVERIFY(red.save(named));
        Element gate{ElementType::And};
        gate.setAppearance(false, named);
        saveCircuitAround(&gate, innerPath);
    }
    QString path = innerPath;
    if (nested) {
        path = dir.filePath("outer.panda");
        IC inner;
        inner.loadFile(innerPath, dir.path());
        saveCircuitAround(&inner, path);
    }

    IC ic;
    ic.loadFile(path, dir.path());
    QVERIFY(QFile::remove(named));
    QVERIFY2(!ic.preview().isNull(), "a file that is gone left the IC without a preview");

    // A load still reports it
    IC later;
    QVERIFY_THROWS_EXCEPTION(Pandaception, later.loadFile(path, dir.path()));
}

void TestICUnit::testAPreviewShowsANestedICWhoseFileIsGone()
{
    // The preview reads the IC's definition again when shown: an IC nested in it whose file is gone since the load is
    // built from what the load read of it, so the preview is the same
    using TestICPreviewHelpers::saveCircuitAround;
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString innerPath = dir.filePath("inner.panda");
    const QString path = dir.filePath("outer.panda");
    Element gate{ElementType::And};
    saveCircuitAround(&gate, innerPath);
    IC inner;
    inner.loadFile(innerPath, dir.path());
    saveCircuitAround(&inner, path);

    IC whole;
    whole.loadFile(path, dir.path());
    IC ic;
    ic.loadFile(path, dir.path());
    const QImage expected = whole.preview().toImage();
    QVERIFY(!expected.isNull());
    QVERIFY(QFile::remove(innerPath));
    QCOMPARE(ic.preview().toImage(), expected);
}

void TestICUnit::testPreviewOfAnOversizedDefinitionIsNotReadAgain()
{
    // A definition past the popup's element limit has no preview, and the hover does not read the definition again to
    // find that out: with its file replaced by a small circuit, which a read would draw, there is still none.
    using TestICPreviewHelpers::saveCircuitAround;
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("oversized.panda");
    WorkSpace workspace;
    for (int i = 0; i <= ICPreviewPopup::MaxElementCount; ++i) {
        workspace.scene()->addItem(ElementFactory::buildElement(ElementType::And));
    }
    QCOMPARE(workspace.save(path), WorkSpace::SaveOutcome::Saved);

    IC ic;
    ic.loadFile(path, dir.path());
    Element gate{ElementType::And};
    saveCircuitAround(&gate, path);
    QVERIFY(ic.preview().isNull());

    // The replaced file does draw one
    IC small;
    small.loadFile(path, dir.path());
    QVERIFY(!small.preview().isNull());
}

void TestICUnit::testShowForIcNullIcIsNoOp()
{
    ICPreviewPopup popup;
    popup.showForIC(nullptr, QPoint(0, 0));

    QVERIFY(popup.pendingIC() == nullptr);
    QVERIFY(!popup.isVisible());
}

void TestICUnit::testShowForIcImmediateWhenAlreadyVisible()
{
    // showForIC() only defers to the 1-second timer while the popup isn't visible yet; once
    // visible (e.g. the cursor moved quickly from one IC to another), it must update immediately.
    IC ic;
    ICPreviewPopup popup;
    popup.show();
    QVERIFY(popup.isVisible());

    popup.showForIC(&ic, QPoint(100, 100));

    QCOMPARE(popup.pendingIC(), &ic);
    // executeShow() ran synchronously (not via the timer): an empty-name, no-preview IC hides
    // the popup again rather than leaving stale content displayed.
    QVERIFY(!popup.isVisible());
}

void TestICUnit::testExecuteShowWithNullPendingIcIsNoOp()
{
    ICPreviewPopup popup;
    popup.executeShow(); // m_pendingIC was never set -- must return before touching anything

    QVERIFY(!popup.isVisible());
}

void TestICUnit::testExecuteShowWithEmptyTitleAndNullPreviewHides()
{
    IC ic; // unloaded: displayName() and preview() are both empty/null
    ICPreviewPopup popup;
    popup.showForIC(&ic, QPoint(50, 50)); // sets m_pendingIC without starting/waiting on the timer

    popup.executeShow();

    QVERIFY(!popup.isVisible());
}

void TestICUnit::testExecuteShowWithTitleAndPreviewShowsBoth()
{
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());
    WorkSpace subWorkspace;
    CircuitBuilder subBuilder(subWorkspace.scene());
    Element sw{ElementType::InputSwitch};
    Element led{ElementType::Led};
    subBuilder.add(&sw, &led);
    subBuilder.connect(&sw, 0, &led, 0);
    const QString subPath = subDir.path() + "/popup_probe.panda";
    QCOMPARE(subWorkspace.save(subPath), WorkSpace::SaveOutcome::Saved);

    auto ic = std::make_unique<IC>();
    ic->loadFile(subPath, subDir.path());
    QVERIFY2(!ic->displayName().isEmpty(), "a loaded IC's display name is its file's basename");
    QVERIFY2(!ic->preview().isNull(), "a small sub-circuit renders a preview");

    ICPreviewPopup popup;
    popup.showForIC(ic.get(), QPoint(50, 50));
    popup.executeShow();

    QVERIFY(popup.isVisible());
}

void TestICUnit::testExecuteShowWithTitleButNullPreviewHidesImageOnly()
{
    // An IC loaded from an empty sub-circuit (0 elements) still gets a real display name (the
    // file's basename), but a circuit with no elements has no preview -- "we still show the name"
    // per executeShow()'s own comment.
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());
    WorkSpace subWorkspace;
    const QString subPath = subDir.path() + "/empty_popup_probe.panda";
    QCOMPARE(subWorkspace.save(subPath), WorkSpace::SaveOutcome::Saved);

    auto ic = std::make_unique<IC>();
    ic->loadFile(subPath, subDir.path());
    QVERIFY2(!ic->displayName().isEmpty(), "a loaded IC's display name is its file's basename");
    QVERIFY2(ic->preview().isNull(), "an empty sub-circuit must not produce a preview pixmap");

    ICPreviewPopup popup;
    popup.showForIC(ic.get(), QPoint(50, 50));
    popup.executeShow();

    QVERIFY(popup.isVisible());
}

void TestICUnit::testEnterEventCancelsHide()
{
    ICPreviewPopup popup;
    popup.scheduleHide(); // arms m_hideTimer
    QVERIFY(popup.m_hideTimer.isActive());

    QEnterEvent event(QPointF(0, 0), QPointF(0, 0), QPointF(0, 0));
    QCoreApplication::sendEvent(&popup, &event);

    QVERIFY2(!popup.m_hideTimer.isActive(), "entering the popup must cancel a pending hide");
}

void TestICUnit::testLeaveEventSchedulesHide()
{
    ICPreviewPopup popup;
    QVERIFY(!popup.m_hideTimer.isActive());

    QEvent event(QEvent::Leave);
    QCoreApplication::sendEvent(&popup, &event);

    QVERIFY2(popup.m_hideTimer.isActive(), "leaving the popup must arm the delayed hide");
}

void TestICUnit::testReloadWithFewerPortsEvictsStalePortMapKeys_data()
{
    QTest::addColumn<bool>("oldFormat");

    QTest::newRow("current format") << false;
    QTest::newRow("2.4 format") << true;
}

void TestICUnit::testReloadWithFewerPortsEvictsStalePortMapKeys()
{
    QFETCH(bool, oldFormat);

    // Fuzz-hardening (surfaced by libFuzzer, see TestSerialization's bugB_ic_blob_shrink
    // fixture): if a re-load's sub-circuit reference resolves to fewer ports than the IC
    // currently has, IC::loadState() must evict the now-dangling portMap keys rather than leave
    // them pointing at ports loadFile() just deleted (a later Connection::load() would
    // otherwise dereference a freed pointer). Reproduced directly: load a real 2-input/
    // 1-output sub-circuit, then feed IC::loadState() a stream whose own input/output lists match
    // that current port count (so both get captured into savedInputKeys/savedOutputKeys), but
    // whose IC-specific "name" field points at a smaller, 1-input/1-output sub-circuit.
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());

    WorkSpace bigWorkspace;
    CircuitBuilder bigBuilder(bigWorkspace.scene());
    Element bigSw1{ElementType::InputSwitch}, bigSw2{ElementType::InputSwitch};
    Element andGate{ElementType::And};
    Element bigLed1{ElementType::Led}, bigLed2{ElementType::Led};
    bigBuilder.add(&bigSw1, &bigSw2, &andGate, &bigLed1, &bigLed2);
    bigBuilder.connect(&bigSw1, 0, &andGate, 0);
    bigBuilder.connect(&bigSw2, 0, &andGate, 1);
    bigBuilder.connect(&andGate, 0, &bigLed1, 0);
    bigBuilder.connect(&andGate, 0, &bigLed2, 0);
    const QString bigPath = subDir.path() + "/big.panda";
    QCOMPARE(bigWorkspace.save(bigPath), WorkSpace::SaveOutcome::Saved);

    WorkSpace smallWorkspace;
    CircuitBuilder smallBuilder(smallWorkspace.scene());
    Element smallSw{ElementType::InputSwitch};
    Element smallLed{ElementType::Led};
    smallBuilder.add(&smallSw, &smallLed);
    smallBuilder.connect(&smallSw, 0, &smallLed, 0);
    const QString smallPath = subDir.path() + "/small.panda";
    QCOMPARE(smallWorkspace.save(smallPath), WorkSpace::SaveOutcome::Saved);

    auto ic = std::make_unique<IC>();
    ic->loadFile(bigPath, subDir.path());
    QCOMPARE(ic->inputSize(), 2);
    QCOMPARE(ic->outputSize(), 2);

    // New-format stream: empty properties map, 2 input entries + 1 output entry (matching the
    // IC's current port count, using Qt's own QMap/QList serialization -- wire-compatible with
    // readBoundedMetadata()/readPortList()'s manual readers), then the IC-specific "name" map
    // pointing at the smaller sub-circuit.
    // An old-format stream (before 4.1) holds the same as a flat sequence, each port under its pointer.
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    if (oldFormat) {
        writeStream << QPointF() << qreal(0) << QString(); // position, rotation, label
        writeStream << quint64(0) << quint64(0) << quint64(0) << quint64(0); // port count bounds
        writeStream << QKeySequence(); // trigger
        for (const quint64 firstKey : {quint64(100), quint64(200)}) { // inputs, then outputs: pointer, name, flags
            writeStream << quint64(2);
            writeStream << firstKey << QString() << 0;
            writeStream << firstKey + 1 << QString() << 0;
        }
        writeStream << QStringLiteral("small.panda");
    } else {
        writeStream << QMap<QString, QVariant>(); // properties: empty

        QMap<QString, QVariant> in0, in1;
        in0["serialId"] = QVariant::fromValue<quint64>(100);
        in1["serialId"] = QVariant::fromValue<quint64>(101);
        writeStream << QList<QMap<QString, QVariant>>{in0, in1};

        QMap<QString, QVariant> out0, out1;
        out0["serialId"] = QVariant::fromValue<quint64>(200);
        out1["serialId"] = QVariant::fromValue<quint64>(201);
        writeStream << QList<QMap<QString, QVariant>>{out0, out1};

        writeStream << QList<QMap<QString, QVariant>>{}; // appearances: none (IC has no appearance slots)

        QMap<QString, QVariant> icMap;
        icMap["name"] = QStringLiteral("small.panda");
        writeStream << icMap;
    }

    QHash<quint64, Port *> portMap;
    SerializationContext context = {portMap, oldFormat ? Versions::V_2_4 : FormatRev::current,
                                    SerializationPurpose::PortableFile, subDir.path()};
    // What an element loaded before this one left: keys of its own ports, which are none of the IC's
    context.loadedInputKeys = {1, 2};
    context.loadedOutputKeys = {3};

    QDataStream readStream(data);
    ic->load(readStream, context);

    QCOMPARE(readStream.status(), QDataStream::Ok);
    QCOMPARE(ic->inputSize(), 1);
    QCOMPARE(ic->outputSize(), 1);

    // Keys 101 and 201 (the second input/output, which no longer exist after the shrink) must
    // have been evicted; keys 100 and 200 (still valid, now pointing at the sole remaining
    // ports) must remain.
    QVERIFY(portMap.contains(100));
    QVERIFY(!portMap.contains(101));
    QVERIFY(portMap.contains(200));
    QVERIFY(!portMap.contains(201));
}

void TestICUnit::testLoadGrowsLinearlyInICs()
{
    // IC::loadState() takes its ports' keys from the load's own record, not from the port map of every port loaded so
    // far, so a circuit's n ICs among m ports cost n plus m, not n times m. An embedded IC reloaded from its unchanged
    // blob skips its sub-circuit, leaving IC::loadState()'s own work, timed against port maps of 250 and 64,000 other ports:
    // about 1 for a linear load, over 100 for a quadratic one. A ratio of the thread's CPU time
    // (TestUtils::ThreadCpuTimer), each the best of nine runs of twenty reloads, the two maps' reloads timed in turn
    // within each run, so that a load which comes and goes falls on both.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    WorkSpace innerWorkspace;
    CircuitBuilder innerBuilder(innerWorkspace.scene());
    Element innerSw{ElementType::InputSwitch};
    Element innerLed{ElementType::Led};
    innerBuilder.add(&innerSw, &innerLed);
    innerBuilder.connect(&innerSw, 0, &innerLed, 0);
    const QString innerPath = dir.filePath("linear_inner.panda");
    QCOMPARE(innerWorkspace.save(innerPath), WorkSpace::SaveOutcome::Saved);
    QFile innerFile(innerPath);
    QVERIFY(innerFile.open(QIODevice::ReadOnly));
    QMap<QString, QByteArray> blobRegistry{{"linear_inner", innerFile.readAll()}};

    // The IC's element: no properties, one input and one output, no appearances, then its blob's name
    using Fields = QMap<QString, QVariant>;
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream << Fields();
    writeStream << QList<Fields>{{{"serialId", QVariant::fromValue<quint64>(1)}}};
    writeStream << QList<Fields>{{{"serialId", QVariant::fromValue<quint64>(2)}}};
    writeStream << QList<Fields>();
    writeStream << Fields{{"name", "linear_inner"}};

    IC ic;
    // Loads the IC as often as asked into a map; false if a load failed or lost the IC's keys
    const auto load = [&](QHash<quint64, Port *> &portMap, const int times) {
        const qsizetype others = portMap.size() - (portMap.contains(1) ? 2 : 0);
        SerializationContext context = {.portMap = portMap, .version = FormatRev::current,
                                        .purpose = SerializationPurpose::PortableFile, .contextDir = dir.path()};
        context.blobRegistry = &blobRegistry;
        bool read = true;
        for (int i = 0; i < times; ++i) {
            QDataStream readStream(data);
            ic.load(readStream, context);
            read = read && (readStream.status() == QDataStream::Ok);
        }
        return read && (ic.inputSize() == 1) && (ic.outputSize() == 1) && (portMap.size() == others + 2)
               && (portMap.value(1) == ic.inputPort(0)) && (portMap.value(2) == ic.outputPort(0));
    };

    // Maps of n other ports, one port under n keys: the load looks at none of them
    InputPort other;
    const auto mapOfOthers = [&other](const int n) {
        QHash<quint64, Port *> portMap;
        for (int i = 0; i < n; ++i) {
            portMap.insert(static_cast<quint64>(1000 + i), &other);
        }
        return portMap;
    };
    QHash<quint64, Port *> fewPorts = mapOfOthers(250);
    QHash<quint64, Port *> manyPorts = mapOfOthers(64000);
    QVERIFY(load(fewPorts, 1)); // the first load builds the sub-circuit
    QVERIFY(load(manyPorts, 1));

    qint64 few = std::numeric_limits<qint64>::max();
    qint64 many = std::numeric_limits<qint64>::max();
    TestUtils::ThreadCpuTimer timer;
    for (int run = 0; run < 9; ++run) {
        timer.start();
        const bool fewLoaded = load(fewPorts, 20);
        few = std::min(few, timer.elapsed());
        timer.start();
        const bool manyLoaded = load(manyPorts, 20);
        many = std::min(many, timer.elapsed());
        QVERIFY(fewLoaded && manyLoaded);
    }
    QVERIFY(few > 0);
    const double growth = static_cast<double>(many) / static_cast<double>(few);
    qInfo() << "growth" << growth;
    QVERIFY2(growth < 10.0,
             qPrintable(QString("reloading an IC took %1 times as long among 256 times the ports").arg(growth)));
}

namespace TestICHoverHelpers {

/// Adds to \a workspace an IC of a switch and an LED, whose file is in \a dir, at \a pos.
IC *hoverProbe(WorkSpace &workspace, const QTemporaryDir &dir, const QPointF &pos = {})
{
    const QString path = dir.filePath("hover_probe.panda");
    if (!QFile::exists(path)) {
        WorkSpace sub;
        CircuitBuilder builder(sub.scene());
        auto *input = ElementFactory::buildElement(ElementType::InputSwitch);
        auto *led = ElementFactory::buildElement(ElementType::Led);
        builder.add(input, led);
        builder.connect(input, 0, led, 0);
        if (sub.save(path) != WorkSpace::SaveOutcome::Saved) {
            return nullptr;
        }
    }
    auto *ic = new IC;
    workspace.scene()->addItem(ic);
    ic->loadFile(path, dir.path());
    ic->setPos(pos);
    return ic;
}

/// Sends \a scene a mouse event of \a type at \a scenePos, at the screen point of the same coordinates, with
/// \a buttons down after it and \a button the one pressed or released.
void sendMouse(Scene *scene, const QEvent::Type type, const QPointF &scenePos, const Qt::MouseButtons buttons,
               const Qt::MouseButton button = Qt::NoButton)
{
    QGraphicsSceneMouseEvent event(type);
    event.setScenePos(scenePos);
    event.setScreenPos(scenePos.toPoint());
    event.setButton(button);
    event.setButtons(buttons);
    QCoreApplication::sendEvent(scene, &event);
}

/// Sends \a scene a mouse move to \a scenePos with \a buttons down.
void moveTo(Scene *scene, const QPointF &scenePos, const Qt::MouseButtons buttons = Qt::NoButton)
{
    sendMouse(scene, QEvent::GraphicsSceneMouseMove, scenePos, buttons);
}

/// The middle of \a ic's body, away from its ports, in scene coordinates.
QPointF bodyOf(const IC &ic)
{
    return ic.mapToScene(ic.boundingRect().center());
}

} // namespace TestICHoverHelpers

using TestICHoverHelpers::bodyOf;
using TestICHoverHelpers::hoverProbe;
using TestICHoverHelpers::moveTo;

void TestICUnit::testHoverOverTheBodyAsksForAPreviewAndFollowsThePointer()
{
    // The pointer coming over an IC's body asks for its preview there, a move over it follows the pointer, and leaving
    // it hides the preview
    const QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    auto *scene = workspace.scene();
    const IC *ic = hoverProbe(workspace, dir);
    QVERIFY(ic);
    const QSignalSpy shown(scene, &Scene::icPreviewRequested);
    const QSignalSpy moved(scene, &Scene::icPreviewMoved);
    const QSignalSpy hidden(scene, &Scene::icPreviewHideRequested);
    const QPointF body = bodyOf(*ic);

    moveTo(scene, body);
    QCOMPARE(shown.count(), 1);
    QCOMPARE(qvariant_cast<IC *>(shown.constFirst().at(0)), ic);
    QCOMPARE(shown.constFirst().at(1).toPoint(), body.toPoint());

    const QPointF further = body + QPointF(1, 1);
    moveTo(scene, further);
    QCOMPARE(shown.count(), 1);
    QCOMPARE(qvariant_cast<IC *>(moved.constLast().at(0)), ic);
    QCOMPARE(moved.constLast().at(1).toPoint(), further.toPoint());
    QCOMPARE(hidden.count(), 0);

    moveTo(scene, ic->sceneBoundingRect().bottomRight() + QPointF(100, 100));
    QCOMPARE(hidden.count(), 1);
    moveTo(scene, ic->sceneBoundingRect().bottomRight() + QPointF(120, 120));
    QCOMPARE(hidden.count(), 1);
}

void TestICUnit::testHoverFromOneICToAnotherHidesTheFirst()
{
    // Going straight from one IC to another hides the first one's preview and asks for the second one's
    const QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    auto *scene = workspace.scene();
    const IC *first = hoverProbe(workspace, dir);
    QVERIFY(first);
    const qreal width = first->boundingRect().width();
    const IC *second = hoverProbe(workspace, dir, first->pos() + QPointF(width / 2, 0));
    QVERIFY(second);
    const QSignalSpy shown(scene, &Scene::icPreviewRequested);
    const QSignalSpy hidden(scene, &Scene::icPreviewHideRequested);

    moveTo(scene, bodyOf(*first) - QPointF(width / 4, 0));
    QCOMPARE(shown.count(), 1);
    QCOMPARE(qvariant_cast<IC *>(shown.constLast().at(0)), first);
    moveTo(scene, bodyOf(*second));
    QCOMPARE(shown.count(), 2);
    QCOMPARE(qvariant_cast<IC *>(shown.constLast().at(0)), second);
    QCOMPARE(hidden.count(), 1);
}

void TestICUnit::testHoverLooksThroughOtherElementsToAnIC()
{
    // Another element asks for no preview, and one over an IC's body leaves the hover to the IC: it takes no hover
    // events
    const QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    auto *scene = workspace.scene();
    const IC *ic = hoverProbe(workspace, dir);
    QVERIFY(ic);
    auto *other = ElementFactory::buildElement(ElementType::InputSwitch);
    scene->addItem(other);
    other->setPos(ic->sceneBoundingRect().bottomRight() + QPointF(200, 200));
    const QSignalSpy shown(scene, &Scene::icPreviewRequested);

    moveTo(scene, other->sceneBoundingRect().center());
    QCOMPARE(shown.count(), 0);

    const QPointF body = bodyOf(*ic);
    other->setZValue(ic->zValue() + 1);
    other->setPos(other->pos() + (body - other->sceneBoundingRect().center()));
    QCOMPARE(scene->items(body, Qt::IntersectsItemShape, Qt::DescendingOrder).constFirst(), other);
    moveTo(scene, body);
    QCOMPARE(shown.count(), 1);
    QCOMPARE(qvariant_cast<IC *>(shown.constFirst().at(0)), ic);
}

void TestICUnit::testHoverStopsAtAnItemThatTakesIt()
{
    // An item over an IC that takes hover events itself, as the inline label editor does, keeps the hover from the IC
    const QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    auto *scene = workspace.scene();
    const IC *ic = hoverProbe(workspace, dir);
    QVERIFY(ic);
    const QPointF body = bodyOf(*ic);
    QGraphicsRectItem cover(QRectF(body - QPointF(2, 2), QSizeF(4, 4)));
    cover.setAcceptHoverEvents(true);
    cover.setZValue(ic->zValue() + 1000);
    scene->addItem(&cover);
    const QSignalSpy shown(scene, &Scene::icPreviewRequested);
    const QSignalSpy hidden(scene, &Scene::icPreviewHideRequested);

    moveTo(scene, body);
    QCOMPARE(shown.count(), 0);
    moveTo(scene, body + QPointF(6, 6));
    QCOMPARE(shown.count(), 1);
    moveTo(scene, body);
    QCOMPARE(hidden.count(), 1);
    scene->removeItem(&cover);
}

void TestICUnit::testHoverWaitsWhileAButtonIsDown()
{
    // Nothing is hovered while a button is down and nothing holds the mouse, as in a rubber-band selection
    const QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    auto *scene = workspace.scene();
    const IC *ic = hoverProbe(workspace, dir);
    QVERIFY(ic);
    const QSignalSpy shown(scene, &Scene::icPreviewRequested);

    moveTo(scene, bodyOf(*ic), Qt::LeftButton);
    QCOMPARE(shown.count(), 0);
    moveTo(scene, bodyOf(*ic));
    QCOMPARE(shown.count(), 1);
}

void TestICUnit::testAPressOverAnICHoversIt()
{
    // A press while nothing holds the mouse hovers what is under the pointer first, as a move would, and the release
    // of the last button of the IC holding the mouse hovers again
    const QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    auto *scene = workspace.scene();
    const IC *ic = hoverProbe(workspace, dir);
    QVERIFY(ic);
    const QSignalSpy shown(scene, &Scene::icPreviewRequested);
    const QSignalSpy moved(scene, &Scene::icPreviewMoved);
    const QPointF body = bodyOf(*ic);

    TestICHoverHelpers::sendMouse(scene, QEvent::GraphicsSceneMousePress, body, Qt::LeftButton, Qt::LeftButton);
    QCOMPARE(shown.count(), 1);
    QCOMPARE(qvariant_cast<IC *>(shown.constFirst().at(0)), ic);
    QCOMPARE(moved.count(), 1);
    QCOMPARE(scene->mouseGrabberItem(), ic);

    TestICHoverHelpers::sendMouse(scene, QEvent::GraphicsSceneMouseRelease, body, Qt::NoButton, Qt::LeftButton);
    QCOMPARE(shown.count(), 1);
    QCOMPARE(moved.count(), 2);
}

void TestICUnit::testLeavingTheViewHidesThePreview()
{
    // The pointer leaving the view hides the preview, and coming back asks for it again
    const QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    auto *scene = workspace.scene();
    const IC *ic = hoverProbe(workspace, dir);
    QVERIFY(ic);
    const QSignalSpy shown(scene, &Scene::icPreviewRequested);
    const QSignalSpy hidden(scene, &Scene::icPreviewHideRequested);
    moveTo(scene, bodyOf(*ic));

    QGraphicsSceneEvent leave(QEvent::GraphicsSceneLeave);
    leave.setWidget(workspace.view()->viewport());
    QCoreApplication::sendEvent(scene, &leave);
    QCOMPARE(hidden.count(), 1);

    moveTo(scene, bodyOf(*ic));
    QCOMPARE(shown.count(), 2);
}

void TestICUnit::testARemovedICIsForgottenWithoutAHide()
{
    // An IC that leaves the scene while hovered, as a deletion takes it, is forgotten without a hide: the pointer
    // moving on over where it was hides nothing
    const QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    auto *scene = workspace.scene();
    IC *ic = hoverProbe(workspace, dir);
    QVERIFY(ic);
    const QSignalSpy hidden(scene, &Scene::icPreviewHideRequested);
    const QPointF body = bodyOf(*ic);
    moveTo(scene, body);

    scene->removeItem(ic);
    const std::unique_ptr<IC> removed(ic);
    QCOMPARE(hidden.count(), 0);
    moveTo(scene, body + QPointF(1, 1));
    QCOMPARE(hidden.count(), 0);
}

void TestICUnit::testHoverThroughAZoomedView()
{
    // Through a view the hover is of what is under the pointer's pixel, mapped through the view's transform
    const QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    auto *scene = workspace.scene();
    const IC *ic = hoverProbe(workspace, dir, QPointF(200, 120));
    QVERIFY(ic);
    GraphicsView view;
    view.setScene(scene);
    view.resize(400, 300);
    view.zoomIn();
    view.zoomIn();
    view.centerOn(ic);
    const QSignalSpy shown(scene, &Scene::icPreviewRequested);

    const QPoint pixel = view.mapFromScene(bodyOf(*ic));
    QMouseEvent move(QEvent::MouseMove, pixel, view.viewport()->mapToGlobal(pixel), Qt::NoButton, Qt::NoButton, Qt::NoModifier);
    QCoreApplication::sendEvent(view.viewport(), &move);
    QCOMPARE(shown.count(), 1);
    QCOMPARE(qvariant_cast<IC *>(shown.constFirst().at(0)), ic);
}

void TestICUnit::testHoverOverPortRequestsPreviewHide()
{
    // isCursorOverPort() checks the hover position against each port's own small circular
    // shape; the scene must request the preview be hidden (not shown) while hovering directly over
    // a pin, which hovers the IC, since the ports take no hover events.
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());
    WorkSpace subWorkspace;
    CircuitBuilder subBuilder(subWorkspace.scene());
    Element sw{ElementType::InputSwitch};
    Element led{ElementType::Led};
    subBuilder.add(&sw, &led);
    subBuilder.connect(&sw, 0, &led, 0);
    const QString subPath = subDir.path() + "/hover_probe.panda";
    QCOMPARE(subWorkspace.save(subPath), WorkSpace::SaveOutcome::Saved);

    WorkSpace workspace;
    auto *ic = new IC;
    workspace.scene()->addItem(ic);
    ic->loadFile(subPath, subDir.path());
    QVERIFY(ic->inputSize() >= 1);

    const QSignalSpy hideSpy(workspace.scene(), &Scene::icPreviewHideRequested);
    const QSignalSpy showSpy(workspace.scene(), &Scene::icPreviewRequested);

    QGraphicsSceneHoverEvent enterEvent(QEvent::GraphicsSceneHoverEnter);
    enterEvent.setPos(ic->inputPort(0)->pos()); // IC-local position exactly at the port's own origin
    enterEvent.setScenePos(ic->mapToScene(ic->inputPort(0)->pos()));
    QCoreApplication::sendEvent(workspace.scene(), &enterEvent);

    // At least one hide, never a show
    const auto hideCountAfterEnter = hideSpy.count();
    QVERIFY2(hideCountAfterEnter >= 1, "hovering over a port must request the preview be hidden");
    QCOMPARE(showSpy.count(), 0);

    QGraphicsSceneHoverEvent moveEvent(QEvent::GraphicsSceneHoverMove);
    moveEvent.setPos(ic->inputPort(0)->pos());
    moveEvent.setScenePos(ic->mapToScene(ic->inputPort(0)->pos()));
    QCoreApplication::sendEvent(workspace.scene(), &moveEvent);

    QVERIFY2(hideSpy.count() > hideCountAfterEnter, "a further hover-move over the port must request hide again");
    QCOMPARE(showSpy.count(), 0);
}

void TestICUnit::testDisplayNameForEmbeddedIc()
{
    // An embedded (blob-backed) IC's displayName() is its blob name, taking priority over any
    // file path -- reached only via the real IC::loadState() blob-registry resolution path, since
    // loadFromBlob() itself doesn't set m_blobName (its caller, IC::loadState(), does).
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());
    WorkSpace subWorkspace;
    CircuitBuilder subBuilder(subWorkspace.scene());
    Element sw{ElementType::InputSwitch};
    Element led{ElementType::Led};
    subBuilder.add(&sw, &led);
    subBuilder.connect(&sw, 0, &led, 0);
    const QString subPath = subDir.path() + "/embedded_probe.panda";
    QCOMPARE(subWorkspace.save(subPath), WorkSpace::SaveOutcome::Saved);

    QFile blobFile(subPath);
    QVERIFY(blobFile.open(QIODevice::ReadOnly));
    const QByteArray blobBytes = blobFile.readAll();
    blobFile.close();

    QMap<QString, QByteArray> blobRegistry;
    blobRegistry["my_embedded_ic"] = blobBytes;

    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream << QMap<QString, QVariant>();          // properties: empty
    writeStream << QList<QMap<QString, QVariant>>{};   // input ports: none (fresh IC has 0)
    writeStream << QList<QMap<QString, QVariant>>{};   // output ports: none
    writeStream << QList<QMap<QString, QVariant>>{};   // appearances: none
    QMap<QString, QVariant> icMap;
    icMap["name"] = QStringLiteral("my_embedded_ic");
    writeStream << icMap;

    QHash<quint64, Port *> portMap;
    SerializationContext context = {portMap, FormatRev::current, SerializationPurpose::PortableFile, subDir.path(), {}, 1, &blobRegistry};

    QDataStream readStream(data);
    IC ic;
    ic.load(readStream, context);

    QCOMPARE(readStream.status(), QDataStream::Ok);
    QCOMPARE(ic.displayName(), QString("my_embedded_ic"));
}

void TestICUnit::testLoadFileDirectlyOpenFailureThrows()
{
#ifdef Q_OS_WIN
    QSKIP("QFile::setPermissions cannot simulate an unreadable file on Windows (uses ACLs, not Unix permission bits)");
#else
    // ICLoader::loadFileDirectly()'s QFile::open(ReadOnly) guard: a path that passes the outer
    // loadFile()'s exists()/isFile() check (the file is really there) but cannot be reopened for
    // reading (permission-stripped) must throw cleanly instead of dereferencing a closed device.
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    const QString path = tempDir.path() + "/unreadable.panda";

    {
        QFile f(path);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write("irrelevant -- open() itself must fail before any of this is parsed");
    }
    QVERIFY(QFile::setPermissions(path, QFileDevice::Permissions()));

    // Sanity: confirm the file really can't be opened for reading under this permission set
    // on this system before relying on it below.
    {
        QFile probe(path);
        QVERIFY(!probe.open(QIODevice::ReadOnly));
    }

    auto ic = std::make_unique<IC>();
    bool threw = false;
    QString message;
    try {
        ic->loadFile("unreadable.panda", tempDir.path());
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }

    QFile::setPermissions(path, QFileDevice::ReadOwner | QFileDevice::WriteOwner);

    QVERIFY2(threw, "Loading a file that cannot be opened for reading must throw");
    QVERIFY2(message.contains("Error opening file"), qPrintable(message));
#endif
}

void TestICUnit::testLoadFileDetectsCircularSelfReference()
{
    // loadFileDirectly()'s cycle-detection guard: a sub-circuit file that references itself
    // must throw instead of recursing until the call stack overflows. Reproduced by having a
    // real IC element load a small circuit as its own sub-circuit, then re-saving over that same
    // file -- IC::save() writes ExternalFilePath::forWriting(m_file, ...), which strips to the
    // bare filename, so the re-saved file's "name" entry becomes a genuine self-reference.
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());
    const QString cyclePath = subDir.path() + "/cycle.panda";

    WorkSpace baseWorkspace;
    CircuitBuilder baseBuilder(baseWorkspace.scene());
    Element sw{ElementType::InputSwitch};
    Element led{ElementType::Led};
    baseBuilder.add(&sw, &led);
    baseBuilder.connect(&sw, 0, &led, 0);
    QCOMPARE(baseWorkspace.save(cyclePath), WorkSpace::SaveOutcome::Saved);

    WorkSpace selfRefWorkspace;
    auto *ic = new IC;
    selfRefWorkspace.scene()->addItem(ic);
    ic->loadFile(cyclePath, subDir.path());
    QVERIFY(ic->inputSize() >= 1);

    QCOMPARE(selfRefWorkspace.save(cyclePath), WorkSpace::SaveOutcome::Saved);

    auto ic2 = std::make_unique<IC>();
    bool threw = false;
    QString message;
    try {
        ic2->loadFile(cyclePath, subDir.path());
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }

    QVERIFY2(threw, "A self-referencing IC file must be rejected as a circular reference, not stack-overflow");
    QVERIFY2(message.contains("Circular IC reference"), qPrintable(message));
}

void TestICUnit::testMigrateFileOpenForWriteFailureThrowsAndCleansUpItems()
{
#ifdef Q_OS_WIN
    QSKIP("QFile::setPermissions cannot make a directory unwritable on Windows (uses ACLs, not Unix permission bits)");
#else
    // migrateFile()'s QSaveFile::open(WriteOnly) guard, plus loadFileDirectly()'s itemsGuard
    // cleanup of a still-live Connection when migration throws before processLoadedItems() ever
    // runs (items is still fully populated at that point -- nothing has been drained yet).
    // Pre-create the versioned backup so createVersionedBackup() no-ops (its own QFile::copy
    // would otherwise throw first, from an unrelated line in Serialization.cpp), then lock the
    // directory so only the QSaveFile::open() this test targets fails.
    const QString srcDir = TestUtils::backwardCompatibilityDir() + "v4.2.0/";
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());

    const QString subName = "dlatch.panda";
    const QString subDst = tempDir.path() + "/" + subName;
    QVERIFY(QFile::copy(srcDir + subName, subDst));

    QVersionNumber oldVersion;
    {
        QFile f(subDst);
        QVERIFY(f.open(QIODevice::ReadOnly));
        QDataStream s(&f);
        oldVersion = Serialization::readPandaHeader(s);
        QVERIFY2(oldVersion < FormatRev::current, "Fixture must be older than current version for this test");
    }

    const QString backupPath = tempDir.path() + "/dlatch.v" + oldVersion.toString() + ".panda";
    QVERIFY(QFile::copy(subDst, backupPath));

    QVERIFY(QFile::setPermissions(tempDir.path(), QFileDevice::ReadOwner | QFileDevice::ExeOwner));

    // Sanity: confirm QSaveFile really can't open under this directory on this system.
    {
        QSaveFile probe(subDst);
        QVERIFY(!probe.open(QIODevice::WriteOnly));
    }

    Application::migrationEnabled = true;
    auto ic = std::make_unique<IC>();
    bool threw = false;
    QString message;
    try {
        ic->loadFile(subName, tempDir.path());
    } catch (const Pandaception &e) {
        threw = true;
        message = e.englishMessage();
    }
    Application::migrationEnabled = false;

    QFile::setPermissions(tempDir.path(),
        QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);

    QVERIFY2(threw, "Migration must throw when the sub-circuit file cannot be reopened for writing");
    QVERIFY2(message.contains("cannot open file for writing"), qPrintable(message));
#endif
}

void TestICUnit::testMigrateFileCommitFailureThrows()
{
#ifdef Q_OS_WIN
    QSKIP("RLIMIT_FSIZE (used to force a deferred QSaveFile write failure) has no Windows equivalent");
#else
    // Same fixture/backup setup as testMigrateFileOpenForWriteFailureThrowsAndCleansUpItems()
    // above, but forces the write to fail after open() succeeds (ScopedTinyFsizeLimit) instead
    // of denying open() itself -- exercises migrateFile()'s commit()-failure guard.
    const QString srcDir = TestUtils::backwardCompatibilityDir() + "v4.2.0/";
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());

    const QString subName = "dlatch.panda";
    const QString subDst = tempDir.path() + "/" + subName;
    QVERIFY(QFile::copy(srcDir + subName, subDst));

    QVersionNumber oldVersion;
    {
        QFile f(subDst);
        QVERIFY(f.open(QIODevice::ReadOnly));
        QDataStream s(&f);
        oldVersion = Serialization::readPandaHeader(s);
        QVERIFY2(oldVersion < FormatRev::current, "Fixture must be older than current version for this test");
    }

    const QString backupPath = tempDir.path() + "/dlatch.v" + oldVersion.toString() + ".panda";
    QVERIFY(QFile::copy(subDst, backupPath));

    Application::migrationEnabled = true;
    auto ic = std::make_unique<IC>();
    bool threw = false;
    QString message;
    {
        TestUtils::ScopedTinyFsizeLimit tinyLimit;
        try {
            ic->loadFile(subName, tempDir.path());
        } catch (const Pandaception &e) {
            threw = true;
            message = e.englishMessage();
        }
    }
    Application::migrationEnabled = false;

    QVERIFY2(threw, "Migration must throw when the re-saved file's commit() fails");
    QVERIFY2(message.contains("failed to commit re-saved file"), qPrintable(message));
#endif
}

void TestICUnit::testLoadBoundaryElementProxiesMultiOutputInputPortNames()
{
    // loadBoundaryElement()'s per-port name proxying (nodeInput->setName(srcPort->name())) only
    // runs for a boundary input element with more than one port. InputRotary defaults to 2
    // outputs (minOutputSize == 2), each explicitly named "0"/"1" at construction -- the
    // matching case for a multi-input boundary *output* (Display7/14/16) is already covered
    // elsewhere.
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());

    WorkSpace subWorkspace;
    CircuitBuilder subBuilder(subWorkspace.scene());
    Element rotary{ElementType::InputRotary};
    QCOMPARE(rotary.outputSize(), 2);
    subBuilder.add(&rotary);
    const QString subPath = subDir.path() + "/rotary_probe.panda";
    QCOMPARE(subWorkspace.save(subPath), WorkSpace::SaveOutcome::Saved);

    auto ic = std::make_unique<IC>();
    ic->loadFile(subPath, subDir.path());

    QCOMPARE(ic->inputSize(), 2);
    QVERIFY2(ic->inputPort(0)->name().endsWith("0"), qPrintable(ic->inputPort(0)->name()));
    QVERIFY2(ic->inputPort(1)->name().endsWith("1"), qPrintable(ic->inputPort(1)->name()));
}

void TestICUnit::testLoadBoundaryPortsLogsSummaryAtVerbosity()
{
    // loadBoundaryPorts()'s qCDebug(three) summary is gated behind logging category "three",
    // which the shared test setup disables by default (Comment::setVerbosity(-1) in
    // TestUtils.cpp) -- bump verbosity just for this load so the line actually executes, then
    // restore it regardless of outcome.
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());

    WorkSpace subWorkspace;
    CircuitBuilder subBuilder(subWorkspace.scene());
    Element sw{ElementType::InputSwitch};
    Element led{ElementType::Led};
    subBuilder.add(&sw, &led);
    subBuilder.connect(&sw, 0, &led, 0);
    const QString subPath = subDir.path() + "/verbosity_probe.panda";
    QCOMPARE(subWorkspace.save(subPath), WorkSpace::SaveOutcome::Saved);

    Comment::setVerbosity(4); // enables categories 0-3, including "three"
    auto ic = std::make_unique<IC>();
    try {
        ic->loadFile(subPath, subDir.path());
    } catch (...) {
        Comment::setVerbosity(-1);
        throw;
    }
    Comment::setVerbosity(-1);

    QCOMPARE(ic->inputSize(), 1);
    QCOMPARE(ic->outputSize(), 1);
}

void TestICUnit::testDeserializeAndLoadEnforcesNestingDepthLimit()
{
    // ICLoader::deserializeAndLoad()'s own nesting-depth guard -- the blob-cache path's
    // counterpart to loadFileDirectly()'s identical-purpose check. Build a chain of blobs,
    // each embedding only its immediate predecessor's bytes directly into the scene's
    // ICRegistry blob map (via blobMapRef(), bypassing ICRegistry::registerBlob()'s own,
    // separate self-containment depth cap -- which would otherwise reject a chain this long
    // before it ever reaches ICLoader).
    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());

    WorkSpace leafWorkspace;
    CircuitBuilder leafBuilder(leafWorkspace.scene());
    Element sw{ElementType::InputSwitch};
    Element led{ElementType::Led};
    leafBuilder.add(&sw, &led);
    leafBuilder.connect(&sw, 0, &led, 0);
    const QString leafPath = tempDir.path() + "/level0.panda";
    QCOMPARE(leafWorkspace.save(leafPath), WorkSpace::SaveOutcome::Saved);

    QFile leafFile(leafPath);
    QVERIFY(leafFile.open(QIODevice::ReadOnly));
    QByteArray prevBytes = leafFile.readAll();
    leafFile.close();
    QString prevKey = QStringLiteral("level0");

    constexpr int kChainLength = 20; // > ICLoader's kMaxICNestingDepth (16)
    bool threw = false;
    QString message;

    for (int level = 1; level <= kChainLength; ++level) {
        WorkSpace levelWorkspace;
        auto *ic = new IC;
        levelWorkspace.scene()->addItem(ic);

        try {
            ic->loadFromBlob(prevBytes, tempDir.path());
        } catch (const Pandaception &e) {
            threw = true;
            message = e.englishMessage();
            break;
        }
        ic->setBlobName(prevKey);
        levelWorkspace.scene()->icRegistry()->blobMapRef()[prevKey] = prevBytes;

        const QString levelPath = tempDir.path() + QString("/level%1.panda").arg(level);
        QCOMPARE(levelWorkspace.save(levelPath), WorkSpace::SaveOutcome::Saved);

        QFile levelFile(levelPath);
        QVERIFY(levelFile.open(QIODevice::ReadOnly));
        prevBytes = levelFile.readAll();
        levelFile.close();
        prevKey = QString("level%1").arg(level);
    }

    QVERIFY2(threw, "A chain of 20 nested embedded-IC blobs must eventually throw a "
                     "nesting-depth exception, not crash or succeed unbounded.");
    QVERIFY2(message.contains("nesting depth", Qt::CaseInsensitive), qPrintable(message));
}
