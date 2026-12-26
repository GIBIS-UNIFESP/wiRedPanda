// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Elements/TestIC.h"

#include <limits>
#include <memory>
#include <utility>

#include <QEnterEvent>
#include <QFile>
#include <QFileInfo>
#include <QGraphicsSceneEvent>
#include <QGraphicsSceneMouseEvent>
#include <QImage>
#include <QKeySequence>
#include <QPainter>
#include <QPixmap>
#include <QPointF>
#include <QSaveFile>
#include <QScopeGuard>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QVersionNumber>

#include "App/Core/Application.h"
#include "App/Core/Common.h"
#include "App/Core/Settings.h"
#include "App/Element/GraphicElement.h"
#include "App/Element/GraphicElements/And.h"
#include "App/Element/GraphicElements/AudioBox.h"
#include "App/Element/GraphicElements/Clock.h"
#include "App/Element/GraphicElements/InputRotary.h"
#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Element/GraphicElements/Led.h"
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

namespace {

QByteArray fileBytes(const QString &path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
}

/// Moves the mouse to \a scenePos of \a scene.
void hover(Scene *scene, const QPointF &scenePos)
{
    QGraphicsSceneHoverEvent event(QEvent::GraphicsSceneHoverMove);
    event.setScenePos(scenePos);
    QCoreApplication::sendEvent(scene, &event);
}

/// Saves a circuit with a switch wired to a LED to \a path. False if it isn't saved.
bool saveSwitchAndLed(const QString &path)
{
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());
    auto *sw = new InputSwitch;
    auto *led = new Led;
    builder.add(sw, led);
    led->setPos(200, 0);
    builder.connect(sw, 0, led, 0);
    return workspace.save(path) == WorkSpace::SaveOutcome::Saved;
}

/// Returns the first IC inside \a ic.
IC *nestedIc(const IC &ic)
{
    for (auto *elm : ic.internalElements()) {
        if (auto *nested = qobject_cast<IC *>(elm)) {
            return nested;
        }
    }
    return nullptr;
}

} // namespace

void TestICUnit::testICLoadFromFile()
{
    // A never-loaded IC's elementType() is trivially IC by construction; this actually
    // loads a real sub-circuit (the established WorkSpace::save() + IC::loadFile() idiom
    // used throughout this file) and checks the load actually took effect.
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());

    WorkSpace subWorkspace;
    CircuitBuilder subBuilder(subWorkspace.scene());
    InputSwitch sw;
    Led led;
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
    InputSwitch sw;
    sw.setLabel("DataIn");
    Led led;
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
    InputSwitch innerSw;
    Led innerLed;
    innerBuilder.add(&innerSw, &innerLed);
    innerBuilder.connect(&innerSw, 0, &innerLed, 0);
    const QString innerPath = subDir.path() + "/nested_inner.panda";
    QCOMPARE(innerWorkspace.save(innerPath), WorkSpace::SaveOutcome::Saved);

    WorkSpace outerWorkspace;
    CircuitBuilder outerBuilder(outerWorkspace.scene());
    InputSwitch outerSw;
    auto *innerIc = new IC;
    innerIc->loadFile(innerPath, subDir.path());
    Led outerLed;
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

    // And load the saved element itself back
    IC ic3;
    QDataStream in(&data, QIODevice::ReadOnly);
    QHash<quint64, Port *> portMap;
    SerializationContext ctx = {portMap, FormatRev::current, SerializationPurpose::PortableFile, subDir.path()};
    ic3.load(in, ctx);
    QCOMPARE(QFileInfo(ic3.file()).fileName(), QStringLiteral("nested_outer.panda"));
    QCOMPARE(ic3.inputSize(), 1);
    QCOMPARE(ic3.outputSize(), 1);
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

    QSignalSpy openSpy(ic, &IC::requestOpenSubCircuit);
    QSignalSpy inlineEditSpy(ic, &GraphicElement::inlineEditRequested);

    QGraphicsSceneMouseEvent event(QEvent::GraphicsSceneMouseDoubleClick);
    event.setScenePos(ic->mapToScene(ic->boundingRect().center()));
    event.setButton(Qt::LeftButton);
    event.setButtons(Qt::LeftButton);
    QCoreApplication::sendEvent(workspace.scene(), &event);

    QCOMPARE(openSpy.count(), 1);
    QCOMPARE(inlineEditSpy.count(), 0);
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
    InputSwitch sw;
    Led led;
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

void TestICUnit::testGeneratePixmapWithNonFiniteBoundsIsNoOp()
{
    // Defense-in-depth: a non-finite port position makes renderBodyBounds() NaN, and
    // QSizeF::toSize() asserts (!qIsNaN) on that -> process abort. The load-side guards
    // (validateFinitePos/validateFiniteAngle) reject this on a real load, so it's forced
    // directly via the port's own public setPos() to exercise the guard deterministically.
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());
    WorkSpace subWorkspace;
    CircuitBuilder subBuilder(subWorkspace.scene());
    InputSwitch sw;
    Led led;
    subBuilder.add(&sw, &led);
    subBuilder.connect(&sw, 0, &led, 0);
    const QString subPath = subDir.path() + "/nonfinite_pixmap_probe.panda";
    QCOMPARE(subWorkspace.save(subPath), WorkSpace::SaveOutcome::Saved);

    auto ic = std::make_unique<IC>();
    ic->loadFile(subPath, subDir.path());
    QVERIFY(ic->inputSize() >= 1);

    ic->inputPort(0)->setPos(std::numeric_limits<qreal>::quiet_NaN(), 0);
    ICRenderer::generatePixmap(*ic); // must return early rather than abort
}

void TestICUnit::testGeneratePreviewPixmapWithNonFiniteBoundsIsNoOp()
{
    IC ic;
    auto elm = std::make_unique<And>();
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
    auto elm1 = std::make_unique<And>();
    auto elm2 = std::make_unique<And>();
    elm1->setPos(0, 0);
    elm2->setPos(100000000, 0);

    QList<QGraphicsItem *> items{elm1.get(), elm2.get()};
    ICRenderer::generatePreviewPixmap(ic, items);

    QVERIFY(ic.previewPixmap().isNull());
}

void TestICUnit::testPreviewRendersOnlyWhenShown()
{
    // A load used to render a preview for every IC, also for those nested in it, which nobody can hover. A circuit
    // built from thousands of ICs needed gigabytes for them.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString innerPath = dir.filePath("inner.panda");
    QVERIFY(saveSwitchAndLed(innerPath));

    WorkSpace outer;
    auto *inner = new IC;
    inner->loadFile(innerPath, dir.path());
    outer.scene()->addItem(inner);
    const QString outerPath = dir.filePath("outer.panda");
    QCOMPARE(outer.save(outerPath), WorkSpace::SaveOutcome::Saved);

    IC ic;
    ic.loadFile(outerPath, dir.path());
    auto *nested = nestedIc(ic);
    QVERIFY(nested);
    QVERIFY2(ic.previewPixmap().isNull(), "loading an IC rendered its preview");
    QVERIFY2(nested->previewPixmap().isNull(), "loading an IC rendered the preview of an IC nested in it");

    QVERIFY2(!ic.preview().isNull(), "the IC shows no preview");
    QCOMPARE(ic.previewPixmap().cacheKey(), ic.preview().cacheKey()); // rendered once
    QVERIFY2(nested->previewPixmap().isNull(), "the IC's preview rendered the preview of an IC nested in it");

    ic.loadFile(outerPath, dir.path());
    QVERIFY2(ic.previewPixmap().isNull(), "a reload kept the preview of the circuit that it replaced");
    QVERIFY(!ic.preview().isNull());
}

void TestICUnit::testPreviewDrawsNestedIcsAsLoaded_data()
{
    QTest::addColumn<bool>("nestedIsEmbedded");
    QTest::addColumn<bool>("outerIsEmbedded");

    QTest::newRow("files") << false << false;
    QTest::newRow("a file in an embedded IC") << false << true;
    QTest::newRow("an embedded IC in a file") << true << false;
    QTest::newRow("embedded") << true << true;
}

void TestICUnit::testPreviewDrawsNestedIcsAsLoaded()
{
    // The preview doesn't load the circuits of nested ICs, but draws them as if it did. Of their unconnected pins, one
    // rests at 1, and the clock is missing its wire: the file that is previewed says neither.
    QFETCH(const bool, nestedIsEmbedded);
    QFETCH(const bool, outerIsEmbedded);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString innerPath = dir.filePath("inner.panda");
    {
        WorkSpace workspace;
        CircuitBuilder builder(workspace.scene());
        auto *wired = new InputSwitch;
        auto *restsAtOne = new InputSwitch;
        auto *clock = new Clock;
        auto *led = new Led;
        builder.add(wired, restsAtOne, clock, led);
        restsAtOne->setPos(0, 100);
        restsAtOne->setOn(true);
        clock->setPos(0, 200);
        led->setPos(200, 0);
        builder.connect(wired, 0, led, 0);
        QCOMPARE(workspace.save(innerPath), WorkSpace::SaveOutcome::Saved);
    }

    const QString outerPath = dir.filePath("outer.panda");
    {
        WorkSpace workspace;
        CircuitBuilder builder(workspace.scene());
        auto *sw = new InputSwitch;
        auto *inner = new IC;
        if (nestedIsEmbedded) {
            workspace.scene()->icRegistry()->setBlob("inner", fileBytes(innerPath));
            inner->setBlobName("inner");
            inner->loadFromBlob(fileBytes(innerPath), dir.path());
        } else {
            inner->loadFile(innerPath, dir.path());
        }
        auto *led = new Led;
        builder.add(sw, inner, led);
        inner->setPos(200, 0);
        led->setPos(400, 0);
        builder.connect(sw, 0, inner, 0);
        builder.connect(inner, 0, led, 0);
        QCOMPARE(workspace.save(outerPath), WorkSpace::SaveOutcome::Saved);
    }

    // The same circuit with its nested IC fully loaded
    IC expected;
    {
        const QByteArray bytes = fileBytes(outerPath);
        QDataStream stream(bytes);
        auto preamble = Serialization::readPreamble(stream);
        auto blobs = Serialization::deserializeBlobRegistry(preamble.metadata, preamble.version);
        QHash<quint64, Port *> portMap;
        SerializationContext context = {.portMap = portMap, .version = preamble.version, .purpose = SerializationPurpose::PortableFile, .contextDir = dir.path()};
        context.blobRegistry = &blobs;
        QDataStream elements(preamble.remainingPayload);
        elements.setVersion(QDataStream::Qt_5_12);
        WorkSpace workspace; // owns the elements after the drawing
        const auto items = Serialization::deserialize(elements, context);
        ICRenderer::generatePreviewPixmap(expected, items);
        for (auto *item : items) {
            workspace.scene()->addItem(item);
        }
    }
    QVERIFY(!expected.previewPixmap().isNull());

    IC ic;
    if (outerIsEmbedded) {
        ic.loadFromBlob(fileBytes(outerPath), dir.path());
    } else {
        ic.loadFile(outerPath, dir.path());
    }
    const auto *nested = nestedIc(ic);
    QVERIFY(nested);
    QCOMPARE(nested->inputSize(), 3);
    QCOMPARE(nested->inputs().at(1)->status(), Status::Active);
    QCOMPARE(nested->inputs().at(2)->status(), Status::Error);

    QVERIFY(QFile::remove(innerPath)); // the preview doesn't need it
    QVERIFY(!ic.preview().isNull());
    QCOMPARE(ic.preview().toImage(), expected.previewPixmap().toImage());
}

void TestICUnit::testPreviewShowsDefaultsForMissingFiles()
{
    // A picture or a sound that is gone since the load shows its default, and doesn't cost the IC its preview
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString picture = dir.filePath("picture.png");
    QImage red(64, 64, QImage::Format_ARGB32);
    red.fill(Qt::red);
    QVERIFY(red.save(picture));
    const QString sound = dir.filePath("sound.wav");
    QVERIFY(QFile::copy(":/Components/Output/Audio/wiredpanda.wav", sound));

    const QString path = dir.filePath("files.panda");
    {
        WorkSpace workspace;
        auto *gate = new And;
        auto *audioBox = new AudioBox;
        workspace.scene()->addItem(gate);
        workspace.scene()->addItem(audioBox);
        audioBox->setPos(200, 0);
        gate->setAppearance(false, picture);
        audioBox->setAudio(sound);
        QCOMPARE(workspace.save(path), WorkSpace::SaveOutcome::Saved);
    }

    IC ic;
    ic.loadFile(path, dir.path());
    const QImage withPicture = ic.preview().toImage();
    QVERIFY(!withPicture.isNull());

    ic.loadFile(path, dir.path());
    QVERIFY(QFile::remove(picture));
    QVERIFY(QFile::setPermissions(sound, QFile::ReadOwner | QFile::WriteOwner));
    QVERIFY(QFile::remove(sound));
    QVERIFY2(!ic.preview().isNull(), "files that are gone cost the IC its preview");
    QVERIFY2(ic.preview().toImage() != withPicture, "the preview shows a picture that is gone");
}

void TestICUnit::testPreviewIsNullWhenTheFileIsGone()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("gone.panda");
    QVERIFY(saveSwitchAndLed(path));

    IC ic;
    ic.loadFile(path, dir.path());
    QVERIFY(QFile::remove(path));

    ICPreviewPopup popup;
    popup.showForIC(&ic, QPoint(50, 50));
    popup.executeShow();
    QVERIFY(ic.previewPixmap().isNull());
    QVERIFY2(popup.isVisible(), "the popup still shows the name");

    // Nor from a file that isn't a circuit any more
    QVERIFY(saveSwitchAndLed(path));
    ic.loadFile(path, dir.path());
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("not a circuit");
    file.close();
    QVERIFY(ic.preview().isNull());
}

void TestICUnit::testPreviewOfAnOversizedCircuitReadsNothing()
{
    // Every read of a circuit logs once when it ends, so the messages count the reads. The load's own is the control.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("oversized.panda");
    {
        WorkSpace workspace;
        for (int i = 0; i <= ICPreviewPopup::MaxElementCount; ++i) {
            workspace.scene()->addItem(new And);
        }
        QCOMPARE(workspace.save(path), WorkSpace::SaveOutcome::Saved);
    }

    static int reads = 0;
    reads = 0;
    Comment::setVerbosity(1);
    const auto previous = qInstallMessageHandler([](QtMsgType, const QMessageLogContext &, const QString &message) {
        reads += message.contains("Finished deserializing.") ? 1 : 0;
    });
    const auto restore = qScopeGuard([previous] {
        qInstallMessageHandler(previous);
        Comment::setVerbosity(-1);
    });

    IC ic;
    ic.loadFile(path, dir.path());
    const int readsByLoad = std::exchange(reads, 0);
    const bool isNull = ic.preview().isNull();
    const int readsByPreview = reads;

    QCOMPARE(readsByLoad, 1);
    QVERIFY(isNull);
    QCOMPARE(readsByPreview, 0);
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
    InputSwitch sw;
    Led led;
    subBuilder.add(&sw, &led);
    subBuilder.connect(&sw, 0, &led, 0);
    const QString subPath = subDir.path() + "/popup_probe.panda";
    QCOMPARE(subWorkspace.save(subPath), WorkSpace::SaveOutcome::Saved);

    auto ic = std::make_unique<IC>();
    ic->loadFile(subPath, subDir.path());
    QVERIFY2(!ic->displayName().isEmpty(), "a loaded IC's display name is its file's basename");
    QVERIFY2(!ic->preview().isNull(), "a small sub-circuit has a preview");

    ICPreviewPopup popup;
    popup.showForIC(ic.get(), QPoint(50, 50));
    popup.executeShow();

    QVERIFY(popup.isVisible());
}

void TestICUnit::testExecuteShowWithTitleButNullPreviewHidesImageOnly()
{
    // An IC loaded from an empty sub-circuit (0 elements) still gets a real display name (the
    // file's basename), but generatePreviewPixmap()'s own elements.isEmpty() guard leaves the
    // preview null -- "we still show the name" per executeShow()'s own comment.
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

void TestICUnit::testReloadWithFewerPortsEvictsStalePortMapKeys()
{
    // Fuzz-hardening (surfaced by libFuzzer, see TestSerialization's bugB_ic_blob_shrink
    // fixture): if a re-load's sub-circuit reference resolves to fewer ports than the IC
    // currently has, IC::load() must evict the now-dangling portMap keys rather than leave
    // them pointing at ports loadFile() just deleted (a later Connection::load() would
    // otherwise dereference a freed pointer). Reproduced directly: load a real 2-input/
    // 1-output sub-circuit, then feed IC::load() a stream whose own input/output lists match
    // that current port count (so both get captured into savedInputKeys/savedOutputKeys), but
    // whose IC-specific "name" field points at a smaller, 1-input/1-output sub-circuit.
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());

    WorkSpace bigWorkspace;
    CircuitBuilder bigBuilder(bigWorkspace.scene());
    InputSwitch bigSw1, bigSw2;
    And andGate;
    Led bigLed1, bigLed2;
    bigBuilder.add(&bigSw1, &bigSw2, &andGate, &bigLed1, &bigLed2);
    bigBuilder.connect(&bigSw1, 0, &andGate, 0);
    bigBuilder.connect(&bigSw2, 0, &andGate, 1);
    bigBuilder.connect(&andGate, 0, &bigLed1, 0);
    bigBuilder.connect(&andGate, 0, &bigLed2, 0);
    const QString bigPath = subDir.path() + "/big.panda";
    QCOMPARE(bigWorkspace.save(bigPath), WorkSpace::SaveOutcome::Saved);

    WorkSpace smallWorkspace;
    CircuitBuilder smallBuilder(smallWorkspace.scene());
    InputSwitch smallSw;
    Led smallLed;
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
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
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

    QHash<quint64, Port *> portMap;
    SerializationContext context = {portMap, FormatRev::current, SerializationPurpose::PortableFile, subDir.path()};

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

void TestICUnit::testOnlyTheLoupeRequestsThePreview()
{
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());
    const QString subPath = subDir.path() + "/hover_probe.panda";
    QVERIFY(saveSwitchAndLed(subPath));

    WorkSpace workspace;
    auto *ic = new IC;
    workspace.scene()->addItem(ic);
    ic->loadFile(subPath, subDir.path());

    QSignalSpy requestSpy(ic, &IC::previewRequested);
    QSignalSpy moveSpy(ic, &IC::previewMoved);
    QSignalSpy hideSpy(ic, &IC::previewHideRequested);

    const QPointF body = ic->boundingRect().center();
    const QPointF loupe = ICRenderer::loupeRect(*ic).center();

    hover(workspace.scene(), ic->mapToScene(body));
    hover(workspace.scene(), ic->mapToScene(ic->outputPort(0)->pos()));
    QCOMPARE(requestSpy.count() + moveSpy.count(), 0);

    hover(workspace.scene(), ic->mapToScene(loupe));
    QCOMPARE(requestSpy.count(), 1);
    hover(workspace.scene(), ic->mapToScene(loupe + QPointF(1, 1)));
    QCOMPARE(requestSpy.count(), 1);
    QCOMPARE(moveSpy.count(), 1);
    QCOMPARE(hideSpy.count(), 0);

    // Once: a request at every move would start the popup's hide delay again and again
    hover(workspace.scene(), ic->mapToScene(body));
    hover(workspace.scene(), ic->mapToScene(body + QPointF(1, 1)));
    QCOMPARE(hideSpy.count(), 1);

    // Back on the loupe, a new request cancels a hide that is still pending
    hover(workspace.scene(), ic->mapToScene(loupe));
    QCOMPARE(requestSpy.count(), 2);
    hover(workspace.scene(), ic->mapToScene(ic->boundingRect().bottomRight() + QPointF(100, 100)));
    QCOMPARE(hideSpy.count(), 2);
}

void TestICUnit::testLoupeIsClearOfThePorts()
{
    // The body grows with the number of ports, and is narrower without inputs or outputs
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("ports.panda");

    for (const auto &[inputs, outputs] : {std::pair{1, 1}, {4, 4}, {5, 5}, {16, 16}, {4, 0}, {0, 4}}) {
        WorkSpace workspace;
        for (int i = 0; i < inputs; ++i) {
            workspace.scene()->addItem(new InputSwitch);
        }
        for (int i = 0; i < outputs; ++i) {
            workspace.scene()->addItem(new Led);
        }
        QCOMPARE(workspace.save(path), WorkSpace::SaveOutcome::Saved);

        IC ic;
        ic.loadFile(path, dir.path());
        QCOMPARE(ic.inputSize(), inputs);
        QCOMPARE(ic.outputSize(), outputs);

        const QRectF loupe = ICRenderer::loupeRect(ic);
        QVERIFY(ic.boundingRect().contains(loupe));
        const auto ports = ic.allPorts();
        for (const auto *port : ports) {
            QVERIFY2(!ic.mapRectFromItem(port, port->shape().boundingRect()).intersects(loupe),
                     qPrintable(QString("the loupe covers a port of an IC with %1 inputs and %2 outputs").arg(inputs).arg(outputs)));
        }
    }
}

void TestICUnit::testLoupeShowsOnlyUnderTheMouse()
{
    const bool originalIcPreviewDisabled = Settings::icPreviewDisabled();
    const auto restoreSetting = qScopeGuard([=] { Settings::setIcPreviewDisabled(originalIcPreviewDisabled); });
    Settings::setIcPreviewDisabled(false);

    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());
    const QString subPath = subDir.path() + "/loupe_probe.panda";
    QVERIFY(saveSwitchAndLed(subPath));

    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *ic = new IC;
    scene->addItem(ic);
    ic->loadFile(subPath, subDir.path());
    workspace.resize(400, 300);
    workspace.view()->centerOn(ic);

    const auto onScreen = [&] { return workspace.view()->viewport()->grab().toImage(); };
    const auto exported = [&] {
        QImage image(200, 200, QImage::Format_ARGB32_Premultiplied);
        image.fill(Qt::white);
        QPainter painter(&image);
        scene->render(&painter, image.rect(), ic->sceneBoundingRect());
        return image;
    };

    const QPointF body = ic->mapToScene(ic->boundingRect().center());
    const QPointF outside = ic->sceneBoundingRect().bottomRight() + QPointF(100, 100);
    const QImage screenBefore = onScreen();
    const QImage exportBefore = exported();

    hover(scene, body);
    QVERIFY2(onScreen() != screenBefore, "an IC under the mouse shows no loupe");
    QVERIFY2(exported() == exportBefore, "the loupe is in a picture of the circuit");

    hover(scene, outside);
    QVERIFY2(onScreen() == screenBefore, "the loupe stayed after the mouse left");

    Settings::setIcPreviewDisabled(true);
    hover(scene, body);
    QVERIFY2(onScreen() == screenBefore, "there is a loupe although the previews are off");
}

void TestICUnit::testDisplayNameForEmbeddedIc()
{
    // An embedded (blob-backed) IC's displayName() is its blob name, taking priority over any
    // file path -- reached only via the real IC::load() blob-registry resolution path, since
    // loadFromBlob() itself doesn't set m_blobName (its caller, IC::load(), does).
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());
    WorkSpace subWorkspace;
    CircuitBuilder subBuilder(subWorkspace.scene());
    InputSwitch sw;
    Led led;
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
    InputSwitch sw;
    Led led;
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
    InputRotary rotary;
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
    InputSwitch sw;
    Led led;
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
    InputSwitch sw;
    Led led;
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
