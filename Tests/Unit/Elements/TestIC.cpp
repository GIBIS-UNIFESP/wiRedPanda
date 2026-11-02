// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Elements/TestIC.h"

#include <algorithm>
#include <cstdlib>
#include <limits>
#include <memory>
#include <vector>

#include <QByteArray>
#include <QCoreApplication>
#include <QDataStream>
#include <QEnterEvent>
#include <QFile>
#include <QGraphicsSceneEvent>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsView>
#include <QHash>
#include <QImage>
#include <QKeySequence>
#include <QList>
#include <QLoggingCategory>
#include <QMap>
#include <QPainter>
#include <QPixmap>
#include <QPointF>
#include <QSaveFile>
#include <QScopeGuard>
#include <QSignalSpy>
#include <QString>
#include <QStyleOptionGraphicsItem>
#include <QTemporaryDir>
#include <QTranslator>
#include <QVariant>
#include <QVersionNumber>

#include "App/Core/Application.h"
#include "App/Core/Common.h"
#include "App/Core/Settings.h"
#include "App/Element/Element.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/IC.h"
#include "App/Element/ICLoader.h"
#include "App/Element/ICPreviewCache.h"
#include "App/Element/ICPreviewPopup.h"
#include "App/Element/ICRenderer.h"
#include "App/Element/PinOrder.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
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

    QSignalSpy openSpy(workspace.scene(), &Scene::icOpenRequested);
    QSignalSpy cancelSpy(workspace.scene(), &Scene::icPreviewCancelRequested);

    QGraphicsSceneMouseEvent event(QEvent::GraphicsSceneMouseDoubleClick);
    event.setScenePos(ic->mapToScene(ic->boundingRect().center()));
    event.setButton(Qt::LeftButton);
    event.setButtons(Qt::LeftButton);
    QCoreApplication::sendEvent(workspace.scene(), &event);

    QCOMPARE(openSpy.count(), 1);
    QCOMPARE(openSpy.constFirst().constFirst().toInt(), ic->id());
    QCOMPARE(cancelSpy.count(), 1);
    QVERIFY(!TestUtils::inlineLabelEditor(workspace.scene()));
}

void TestICUnit::testAnUnloadedIcTurnsAboutItsFootprint()
{
    // An IC has no picture: before its definition loads its body is the bare 64x64 footprint, and it turns about that
    // footprint's centre, as a loaded one does about its own, so an orientation a file applies before the load stays
    // where it was saved.
    IC ic;
    QCOMPARE(ic.body().body, QRectF(0, 0, 64, 64));
    QCOMPARE(ic.body().centre, QPointF(32, 32));
    QCOMPARE(ic.transformOriginPoint(), QPointF(32, 32));
}

void TestICUnit::testAnUnloadedIcIsDrawnAsAnEmptyPackage()
{
    // Its footprint the bare 64x64 square, an IC whose definition has not loaded is drawn as a loaded one is, a grey
    // package from x = 7 to 57
    IC ic;
    QImage image(QSize(104, 104), QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);
    QPainter painter(&image);
    painter.translate(20, 20);
    QStyleOptionGraphicsItem option;
    ic.paint(&painter, &option, nullptr);
    painter.end();

    // Inside the package, clear of the mascot, the notch and the shadow; and outside it
    QCOMPARE(image.pixelColor(20 + 10, 20 + 6), QColor(126, 126, 126));
    QCOMPARE(image.pixelColor(20 + 54, 20 + 50), QColor(126, 126, 126));
    QCOMPARE(image.pixelColor(20 + 3, 20 + 32).alpha(), 0);
    QCOMPARE(image.pixelColor(20 + 61, 20 + 32).alpha(), 0);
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
    auto elm = std::make_unique<Element>(ElementType::And);
    elm->setPos(std::numeric_limits<qreal>::quiet_NaN(), 0);

    QList<QGraphicsItem *> items{elm.get()};
    const QPixmap preview = ICRenderer::generatePreviewPixmap(items);

    QVERIFY2(preview.isNull(), "a non-finite item bounding rect must reset the preview to null, not abort");
}

void TestICUnit::testGeneratePreviewPixmapWithANaNOriginIsNoOp()
{
    // A line's size stays finite at a NaN position, so only the origin check refuses it
    std::unique_ptr<Element> elm(ElementFactory::buildElement(ElementType::Line));
    elm->setPos(QPointF(std::numeric_limits<qreal>::quiet_NaN(), 0));

    QList<QGraphicsItem *> items{elm.get()};
    const QPixmap preview = ICRenderer::generatePreviewPixmap(items);

    QVERIFY2(preview.isNull(), "a NaN origin with a finite size must reset the preview to null");
}

void TestICUnit::testGeneratePreviewPixmapWithDegenerateAspectRatioIsEmpty()
{
    // An extremely wide/thin circuit layout scales down to a QSize with one dimension
    // rounding to 0 (empty), which must reset the preview to null rather than construct a
    // degenerate QPixmap.
    auto elm1 = std::make_unique<Element>(ElementType::And);
    auto elm2 = std::make_unique<Element>(ElementType::And);
    elm1->setPos(0, 0);
    elm2->setPos(100000000, 0);

    QList<QGraphicsItem *> items{elm1.get(), elm2.get()};
    const QPixmap preview = ICRenderer::generatePreviewPixmap(items);

    QVERIFY(preview.isNull());
}

void TestICUnit::testGeneratePreviewPixmapScalesAnExtentBeyondIntRange()
{
    // A finite extent past int's range is scaled down before it is rounded to whole pixels, so it fits the popup like
    // any other, keeping its aspect ratio.
    auto elm1 = std::make_unique<Element>(ElementType::And);
    auto elm2 = std::make_unique<Element>(ElementType::And);
    elm1->setPos(0, 0);
    elm2->setPos(2e11, 1e11);

    QList<QGraphicsItem *> items{elm1.get(), elm2.get()};
    const QPixmap preview = ICRenderer::generatePreviewPixmap(items);

    QVERIFY2(!preview.isNull(), "an extent past int's range must still scale to a preview");
    QVERIFY(preview.width() <= ICPreviewPopup::MaxWidth);
    QVERIFY(preview.height() <= ICPreviewPopup::MaxHeight);
    QVERIFY2(std::abs(preview.width() - (2 * preview.height())) <= 2,
             qPrintable(QString("a 2:1 extent made a %1x%2 preview").arg(preview.width()).arg(preview.height())));
}

void TestICUnit::testAPreviewShowsTheDefaultForAPictureThatIsGone()
{
    // The preview reads the IC's file again when shown: a picture its circuit names that is gone since the load shows
    // its default there, as in the scene, instead of leaving the IC without a preview
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());
    const QString png = subDir.filePath("custom.png");
    QImage red(64, 64, QImage::Format_ARGB32);
    red.fill(Qt::red);
    QVERIFY(red.save(png));

    WorkSpace innerWorkspace;
    CircuitBuilder innerBuilder(innerWorkspace.scene());
    Element innerSw{ElementType::InputSwitch};
    Element innerLed{ElementType::Led};
    innerBuilder.add(&innerSw, &innerLed);
    innerBuilder.connect(&innerSw, 0, &innerLed, 0);
    auto *gate = ElementFactory::buildElement(ElementType::And);
    innerWorkspace.scene()->addItem(gate);
    gate->setAppearance(false, png);
    const QString innerPath = subDir.filePath("pictured.panda");
    QCOMPARE(innerWorkspace.save(innerPath), WorkSpace::SaveOutcome::Saved);

    IC ic;
    ic.loadFile(innerPath, subDir.path());
    QVERIFY(QFile::remove(png));
    QVERIFY2(!ic.preview().isNull(), "a picture that is gone left the IC without a preview");
}

void TestICUnit::testAPreviewShowsTheDefaultForAPictureOneICDeeperThatIsGone()
{
    // The same, one sub-circuit down: the previewed circuit holds an IC whose picture is gone. The preview's read of that
    // nested IC falls back to the default, as a nested load does on a snapshot restore, instead of leaving no preview
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());
    const QString png = subDir.filePath("custom.png");
    QImage red(64, 64, QImage::Format_ARGB32);
    red.fill(Qt::red);
    QVERIFY(red.save(png));

    WorkSpace innerWorkspace;
    auto *gate = ElementFactory::buildElement(ElementType::And);
    innerWorkspace.scene()->addItem(gate);
    gate->setAppearance(false, png);
    const QString innerPath = subDir.filePath("pictured.panda");
    QCOMPARE(innerWorkspace.save(innerPath), WorkSpace::SaveOutcome::Saved);

    WorkSpace middleWorkspace;
    auto *nested = new IC;
    middleWorkspace.scene()->addItem(nested);
    nested->loadFile(innerPath, subDir.path());
    const QString middlePath = subDir.filePath("middle.panda");
    QCOMPARE(middleWorkspace.save(middlePath), WorkSpace::SaveOutcome::Saved);

    IC ic;
    ic.loadFile(middlePath, subDir.path());
    QVERIFY(QFile::remove(png));
    QVERIFY2(!ic.preview().isNull(), "a picture one IC deeper that is gone left the IC without a preview");
}

void TestICUnit::testAPreviewRendersOnlyWhenShown()
{
    // A preview is rendered when the popup first shows it, never by a load: an IC nested in another's circuit is never
    // shown (fuzz_ic_file's ic_heavy.panda loaded as an IC held 7,494 previews, 1.2 GB), and a circuit of thousands of
    // instances of one IC held a copy for each (ic_heavy.panda opened: 2,000 previews of 368 KB, 4.1 s and 1.17 GB).
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());

    WorkSpace innerWorkspace;
    CircuitBuilder innerBuilder(innerWorkspace.scene());
    Element innerSw{ElementType::InputSwitch};
    Element innerLed{ElementType::Led};
    innerBuilder.add(&innerSw, &innerLed);
    innerBuilder.connect(&innerSw, 0, &innerLed, 0);
    const QString innerPath = subDir.path() + "/preview_inner.panda";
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
    const QString outerPath = subDir.path() + "/preview_outer.panda";
    QCOMPARE(outerWorkspace.save(outerPath), WorkSpace::SaveOutcome::Saved);

    const int beforeLoad = ICPreviewCache::renderCount();
    IC ic;
    ic.loadFile(outerPath, subDir.path());
    QCOMPARE(ICPreviewCache::renderCount(), beforeLoad);

    IC *nestedIc = nullptr;
    for (auto *elm : ic.internalElements()) {
        if (auto *candidate = qobject_cast<IC *>(elm)) {
            QVERIFY2(!nestedIc, "the loaded IC holds one nested IC");
            nestedIc = candidate;
        }
    }
    QVERIFY(nestedIc);

    // Asking for the outer preview renders that one only: the nested IC is never asked, so renders none
    const int beforeShown = ICPreviewCache::renderCount();
    QVERIFY2(!ic.preview().isNull(), "the preview renders when shown");
    QCOMPARE(ICPreviewCache::renderCount() - beforeShown, 1);

    // Kept: a second ask renders nothing
    QVERIFY(!ic.preview().isNull());
    QCOMPARE(ICPreviewCache::renderCount() - beforeShown, 1);

    // A reload of unchanged bytes finds the definition the IC holds, so the preview kept is the one shown (a changed
    // file's reload renders its own: TestICPreviewCache::testReloadAsksForItsOwn)
    ic.loadFile(outerPath, subDir.path());
    const int beforeReload = ICPreviewCache::renderCount();
    QVERIFY(!ic.preview().isNull());
    QCOMPARE(ICPreviewCache::renderCount() - beforeReload, 0);
}

namespace {

/// Tags every translated string, as a translation would, so a name shown in the current language reads differently
/// from its source.
class TagTranslator : public QTranslator
{
public:
    QString translate(const char *, const char *sourceText, const char * = nullptr, int = -1) const override
    {
        return QString::fromUtf8(sourceText) + QStringLiteral("_T");
    }
};

/// Saves a circuit of one 7-segment display, whose segments are the IC's pins, as a .panda file at \a path.
void saveDisplayCircuit(const QString &path)
{
    WorkSpace workspace;
    workspace.scene()->addItem(ElementFactory::buildElement(ElementType::Display7));
    QCOMPARE(workspace.save(path), WorkSpace::SaveOutcome::Saved);
}

} // namespace

void TestICUnit::testPinNameIsDerivedAndShowsTheCurrentLanguage()
{
    // A display's segment pins name themselves from its translated text: asked for under a translation, the name is
    // translated, and its source name is not
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("display_pins.panda");
    saveDisplayCircuit(path);

    IC ic;
    ic.loadFile(path, dir.path());
    QVERIFY(ic.outputSize() > 0);
    const QString source = ic.outputPort(0)->sourceName();
    QVERIFY(!source.isEmpty());
    QVERIFY(!ic.outputPort(0)->name().contains(QStringLiteral("_T")));

    TagTranslator tagger;
    QCoreApplication::installTranslator(&tagger);
    QVERIFY2(ic.outputPort(0)->name().contains(QStringLiteral("_T")),
             "a pin's name asked for under a translation must be translated");
    QCOMPARE(ic.outputPort(0)->sourceName(), source);

    QCoreApplication::removeTranslator(&tagger);
    QVERIFY2(!ic.outputPort(0)->name().contains(QStringLiteral("_T")),
             "a pin's name asked for after the translation is removed must be in the language current then");
}

void TestICUnit::testPortableSaveHoldsNoTranslatedPinName()
{
    // A portable stream holds no pin name for any element, so an IC saved under a translation writes none of its
    // translated pin names: the bytes hold no UTF-16 "_T", the tag TagTranslator puts on each name
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("display_pins_portable.panda");
    saveDisplayCircuit(path);

    TagTranslator tagger;
    QCoreApplication::installTranslator(&tagger);
    auto ic = std::make_unique<IC>();
    ic->loadFile(path, dir.path());
    QVERIFY2(ic->outputPort(0)->name().contains(QStringLiteral("_T")), "the pin must be named under the translation");

    QByteArray bytes;
    QDataStream stream(&bytes, QIODevice::WriteOnly);
    ic->save(stream, {.purpose = SerializationPurpose::PortableFile});
    QCoreApplication::removeTranslator(&tagger);

    // QDataStream writes a QString as big-endian UTF-16: "_" is 0x005F and "T" is 0x0054
    const QByteArray tag = QByteArray::fromRawData("\x00\x5f\x00\x54", 4);
    QVERIFY2(!bytes.contains(tag), "a portable stream must hold no translated pin name");
}

void TestICUnit::testSavedHeaderNamesAreThePinsSourceNames()
{
    // The header names each pin as the loaded IC does: an unlabelled element by its type, a labelled one by its label, a
    // pin of a multi-pin element with its port's name, and no name empty or led by a space
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());
    auto *clock = ElementFactory::buildElement(ElementType::Clock);
    auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
    sw->setLabel("SW");
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary);
    auto *plainLed = ElementFactory::buildElement(ElementType::Led);
    auto *namedLed = ElementFactory::buildElement(ElementType::Led);
    namedLed->setLabel("L");
    auto *display = ElementFactory::buildElement(ElementType::Display7);
    clock->setPos(0, 0);
    sw->setPos(0, 100);
    rotary->setPos(0, 200);
    plainLed->setPos(400, 0);
    namedLed->setPos(400, 100);
    display->setPos(400, 200);
    builder.add(clock, sw, rotary, plainLed, namedLed, display);

    const QString path = dir.filePath("header.panda");
    QCOMPARE(workspace.save(path), WorkSpace::SaveOutcome::Saved);
    QFile saved(path);
    QVERIFY(saved.open(QIODevice::ReadOnly));
    QByteArray savedBytes = saved.readAll();
    QDataStream savedStream(&savedBytes, QIODevice::ReadOnly);
    const QMap<QString, QVariant> metadata = Serialization::readPreamble(savedStream).metadata;
    const QStringList inputLabels = metadata.value("inputLabels").toStringList();
    const QStringList outputLabels = metadata.value("outputLabels").toStringList();
    QVERIFY(inputLabels.contains("Clock"));
    QVERIFY(inputLabels.contains("SW"));
    QVERIFY(outputLabels.contains("Led"));
    QVERIFY(outputLabels.contains("L"));

    IC ic;
    ic.loadFile(path, dir.path());

    QCOMPARE(ic.inputSize(), inputLabels.size());
    QCOMPARE(ic.outputSize(), outputLabels.size());
    for (int i = 0; i < ic.inputSize(); ++i) {
        const QString name = ic.inputPort(i)->sourceName();
        QCOMPARE(name, inputLabels.at(i));
        QVERIFY2(!name.isEmpty() && !name.startsWith(' '), qPrintable(name));
    }
    for (int i = 0; i < ic.outputSize(); ++i) {
        const QString name = ic.outputPort(i)->sourceName();
        QCOMPARE(name, outputLabels.at(i));
        QVERIFY2(!name.isEmpty() && !name.startsWith(' '), qPrintable(name));
    }
}

void TestICUnit::testSavedHeaderHoldsNoInterfaceLanguage()
{
    // A file saved under a translation names its pins in the source language
    TagTranslator tagger;
    QCoreApplication::installTranslator(&tagger);
    const auto removeTagger = qScopeGuard([&tagger] { QCoreApplication::removeTranslator(&tagger); });

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("header.panda");
    saveDisplayCircuit(path);

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly));
    QDataStream stream(&file);
    const auto preamble = Serialization::readPreamble(stream);
    const QStringList header = preamble.metadata.value(QStringLiteral("outputLabels")).toStringList();
    QVERIFY(!header.isEmpty());
    for (const QString &name : header) {
        QVERIFY2(!name.contains(QStringLiteral("_T")), qPrintable(QStringLiteral("saved pin name %1").arg(name)));
    }
}

void TestICUnit::testPinNamesCarryNoGenericProperties()
{
    // A clock's frequency and an LED's colour are not part of the pin name
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("clock_led.panda");
    {
        WorkSpace workspace;
        auto *clock = ElementFactory::buildElement(ElementType::Clock);
        clock->setParam(ParamId::Frequency, 5.0);
        auto *led = ElementFactory::buildElement(ElementType::Led);
        led->setParam(ParamId::Colour, QStringLiteral("Red"));
        workspace.scene()->addItem(clock);
        workspace.scene()->addItem(led);
        QCOMPARE(workspace.save(path), WorkSpace::SaveOutcome::Saved);
    }

    IC ic;
    ic.loadFile(path, dir.path());
    QCOMPARE(ic.inputSize(), 1);
    QCOMPARE(ic.outputSize(), 1);
    QCOMPARE(ic.inputPort(0)->name(), QStringLiteral("Clock"));
    QCOMPARE(ic.outputPort(0)->name(), QStringLiteral("Led"));
}

void TestICUnit::testEmbeddedICPinNamesAreDerivedToo()
{
    // An embedded IC, loaded from its blob, names its pins the same way: under a translation, then after it
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("embedded_display.panda");
    saveDisplayCircuit(path);
    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly));
    const QByteArray blob = file.readAll();

    IC ic;
    ICLoader::loadFromBlob(ic, blob, dir.path());
    QVERIFY(ic.outputSize() > 0);
    QVERIFY(!ic.outputPort(0)->name().contains(QStringLiteral("_T")));

    TagTranslator tagger;
    QCoreApplication::installTranslator(&tagger);
    QVERIFY2(ic.outputPort(0)->name().contains(QStringLiteral("_T")), "an embedded IC's pin must be derived too");
    QCoreApplication::removeTranslator(&tagger);
    QVERIFY(!ic.outputPort(0)->name().contains(QStringLiteral("_T")));
}

namespace {

/// Returns an Input element labelled \a label, standing at \a pos.
Element *inputLabelled(const QString &label, const QPointF &pos)
{
    auto *elm = ElementFactory::buildElement(ElementType::InputButton);
    elm->setLabel(label);
    elm->setPos(pos);
    return elm;
}

/// Returns the element of \a workspace labelled \a label, or null.
Element *elementLabelled(WorkSpace &workspace, const QString &label)
{
    for (auto *elm : workspace.scene()->elements()) {
        if (elm->label() == label) {
            return elm;
        }
    }
    return nullptr;
}

/// Returns the element ids a saved file holds under \a key, in its order.
QVector<quint64> savedIdsOf(const QString &path, const QString &key)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return {}; // the caller's comparison then fails on the empty order
    }
    QDataStream stream(&file);
    QVector<quint64> ids;
    for (const QString &entry : Serialization::readPreamble(stream).metadata.value(key).toStringList()) {
        ids.append(entry.toULongLong());
    }
    return ids;
}

/// Rewrites the metadata of the .panda file at \a path with \a edit; the elements stay as they were.
template<typename Edit>
void rewriteMetadata(const QString &path, Edit edit)
{
    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly));
    QDataStream stream(&file);
    auto preamble = Serialization::readPreamble(stream);
    file.close();

    edit(preamble.metadata);
    QByteArray payload;
    QDataStream payloadStream(&payload, QIODevice::WriteOnly);
    payloadStream.setVersion(QDataStream::Qt_5_12);
    payloadStream << preamble.metadata;
    payload.append(preamble.remainingPayload);

    QFile out(path);
    QVERIFY(out.open(QIODevice::WriteOnly | QIODevice::Truncate));
    QDataStream outStream(&out);
    Serialization::writePandaHeader(outStream);
    Serialization::writePayload(outStream, payload);
}

} // namespace

void TestICUnit::testAnOlderFileKeepsItsPinsOrderByPosition()
{
    // A file saved before pins kept an order holds none, so its pins take the order their positions gave, read before
    // the load snaps them: A (at 100,20) stands above B (at 0,23), and the snap moves A to the right of B, which the
    // order must not follow
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("older_pins.panda");
    WorkSpace workspace;
    workspace.scene()->addItem(inputLabelled(QStringLiteral("A"), QPointF(100, 20)));
    workspace.scene()->addItem(inputLabelled(QStringLiteral("B"), QPointF(0, 23)));
    QCOMPARE(workspace.save(path), WorkSpace::SaveOutcome::Saved);
    rewriteMetadata(path, [](QMap<QString, QVariant> &meta) {
        meta.remove(QStringLiteral("inputOrder"));
        meta.remove(QStringLiteral("outputOrder"));
    });

    IC ic;
    ic.loadFile(path, dir.path());
    QCOMPARE(ic.inputSize(), 2);
    QVERIFY2(ic.inputPort(0)->sourceName().startsWith(QStringLiteral("A")), "pin A must stay first");
    QVERIFY2(ic.inputPort(1)->sourceName().startsWith(QStringLiteral("B")), "pin B must stay second");

    // The workspace takes the same order from the file, before the snap, and saves it under its own keys
    const QString again = dir.filePath("older_pins_again.panda");
    WorkSpace loaded;
    loaded.load(path);
    const quint64 keyA = PinOrder::liveKey(elementLabelled(loaded, QStringLiteral("A"))->outputPort(0));
    const quint64 keyB = PinOrder::liveKey(elementLabelled(loaded, QStringLiteral("B"))->outputPort(0));
    QCOMPARE(loaded.save(again), WorkSpace::SaveOutcome::Saved);
    QCOMPARE(savedIdsOf(again, QStringLiteral("inputOrder")), (QVector<quint64>{keyA, keyB}));
}

void TestICUnit::testLoadSnapsEveryElementToTheGrid()
{
    // Every element snaps on load, the boundary elements and the others alike; A lands on (104,24) from (100,20)
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("snapped.panda");
    WorkSpace workspace;
    workspace.scene()->addItem(inputLabelled(QStringLiteral("A"), QPointF(100, 20)));
    workspace.scene()->addItem(inputLabelled(QStringLiteral("B"), QPointF(0, 23)));
    auto *gate = ElementFactory::buildElement(ElementType::And);
    gate->setLabel(QStringLiteral("G"));
    gate->setPos(QPointF(3, 5));
    workspace.scene()->addItem(gate);
    QCOMPARE(workspace.save(path), WorkSpace::SaveOutcome::Saved);
    rewriteMetadata(path, [](QMap<QString, QVariant> &meta) {
        meta.remove(QStringLiteral("inputOrder"));
        meta.remove(QStringLiteral("outputOrder"));
    });

    WorkSpace loaded;
    loaded.load(path);
    QCOMPARE(elementLabelled(loaded, QStringLiteral("A"))->pos(), QPointF(104, 24));
    QCOMPARE(elementLabelled(loaded, QStringLiteral("B"))->pos(), QPointF(0, 24));
    const QPointF gatePos = elementLabelled(loaded, QStringLiteral("G"))->pos();
    QVERIFY(qFuzzyIsNull(std::remainder(gatePos.x(), 8.0)));
    QVERIFY(qFuzzyIsNull(std::remainder(gatePos.y(), 8.0)));
}

void TestICUnit::testASavedOrderGivesThePinsOrder()
{
    // A file's saved order decides the pins' order, even against their positions: A (at 0,20) stands first by position,
    // and the saved order puts B first
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("saved_order.panda");
    WorkSpace workspace;
    auto *a = inputLabelled(QStringLiteral("A"), QPointF(0, 20));
    auto *b = inputLabelled(QStringLiteral("B"), QPointF(100, 20));
    workspace.scene()->addItem(a);
    workspace.scene()->addItem(b);
    const quint64 idA = PinOrder::liveKey(a->outputPort(0));
    const quint64 idB = PinOrder::liveKey(b->outputPort(0));
    QCOMPARE(workspace.save(path), WorkSpace::SaveOutcome::Saved);
    rewriteMetadata(path, [idA, idB](QMap<QString, QVariant> &meta) {
        meta[QStringLiteral("inputOrder")] = QStringList{QString::number(idB), QString::number(idA)};
    });

    IC ic;
    ic.loadFile(path, dir.path());
    QCOMPARE(ic.inputSize(), 2);
    QVERIFY2(ic.inputPort(0)->sourceName().startsWith(QStringLiteral("B")), "the saved order puts B first");
}

void TestICUnit::testASavedOrderIsKeptOnSave()
{
    // A pin keeps its place when its circuit is saved again, though its position alone would put it elsewhere
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("kept_order.panda");
    const QString again = dir.filePath("kept_order_again.panda");
    WorkSpace workspace;
    auto *a = inputLabelled(QStringLiteral("A"), QPointF(0, 20));
    auto *b = inputLabelled(QStringLiteral("B"), QPointF(100, 20));
    workspace.scene()->addItem(a);
    workspace.scene()->addItem(b);
    const quint64 idA = PinOrder::liveKey(a->outputPort(0));
    const quint64 idB = PinOrder::liveKey(b->outputPort(0));
    QCOMPARE(workspace.save(path), WorkSpace::SaveOutcome::Saved);
    rewriteMetadata(path, [idA, idB](QMap<QString, QVariant> &meta) {
        meta[QStringLiteral("inputOrder")] = QStringList{QString::number(idB), QString::number(idA)};
    });

    WorkSpace loaded;
    loaded.load(path);
    QCOMPARE(loaded.save(again), WorkSpace::SaveOutcome::Saved);
    QCOMPARE(savedIdsOf(again, QStringLiteral("inputOrder")), (QVector<quint64>{idB, idA}));
}

void TestICUnit::testAMovedPinIsPlacedByItsPositionAtSave()
{
    // A pin moved since the load is placed by its new position at save; the pin that stayed keeps its place
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("moved_pin.panda");
    const QString moved = dir.filePath("moved_pin_saved.panda");
    WorkSpace workspace;
    auto *a = inputLabelled(QStringLiteral("A"), QPointF(0, 20));
    auto *b = inputLabelled(QStringLiteral("B"), QPointF(0, 40));
    workspace.scene()->addItem(a);
    workspace.scene()->addItem(b);
    const quint64 idA = PinOrder::liveKey(a->outputPort(0));
    const quint64 idB = PinOrder::liveKey(b->outputPort(0));
    QCOMPARE(workspace.save(path), WorkSpace::SaveOutcome::Saved);

    WorkSpace loaded;
    loaded.load(path);
    elementLabelled(loaded, QStringLiteral("A"))->setPos(QPointF(0, 80));
    QCOMPARE(loaded.save(moved), WorkSpace::SaveOutcome::Saved);
    QCOMPARE(savedIdsOf(moved, QStringLiteral("inputOrder")), (QVector<quint64>{idB, idA}));
}

void TestICUnit::testANewPinIsInsertedByPosition()
{
    // A pin added since the load takes its place by position among the others: C (at y 32) goes between A (24) and B (40)
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("new_pin.panda");
    const QString added = dir.filePath("new_pin_saved.panda");
    WorkSpace workspace;
    auto *a = inputLabelled(QStringLiteral("A"), QPointF(0, 24));
    auto *b = inputLabelled(QStringLiteral("B"), QPointF(0, 40));
    workspace.scene()->addItem(a);
    workspace.scene()->addItem(b);
    const quint64 idA = PinOrder::liveKey(a->outputPort(0));
    const quint64 idB = PinOrder::liveKey(b->outputPort(0));
    QCOMPARE(workspace.save(path), WorkSpace::SaveOutcome::Saved);

    WorkSpace loaded;
    loaded.load(path);
    auto *c = inputLabelled(QStringLiteral("C"), QPointF(0, 32));
    loaded.scene()->addItem(c);
    const quint64 idC = PinOrder::liveKey(c->outputPort(0));
    QCOMPARE(loaded.save(added), WorkSpace::SaveOutcome::Saved);
    QCOMPARE(savedIdsOf(added, QStringLiteral("inputOrder")), (QVector<quint64>{idA, idC, idB}));
}

void TestICUnit::testLoadGrowsLinearlyInICs()
{
    // IC::loadState() takes its ports' keys from the load's own record, not from the port map of every port loaded so
    // far, so a circuit's n ICs among m ports cost n plus m, not n times m. An embedded IC reloaded from its unchanged
    // blob skips its sub-circuit, leaving IC::loadState()'s own work, timed against port maps of 250 and 64,000 other
    // ports: 0.6 to 1.2 for a linear load with eight copies of the test running at once, and about 500 for a quadratic
    // one. A ratio of the thread's CPU time (TestUtils::ThreadCpuTimer), each the best of nine runs of twenty reloads,
    // the two maps' reloads timed in turn within each run, so that a load which comes and goes falls on both.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    WorkSpace innerWorkspace;
    CircuitBuilder innerBuilder(innerWorkspace.scene());
    Element innerSw{ElementType::InputSwitch};
    Element innerLed{ElementType::Led};
    innerBuilder.add(&innerSw, &innerLed);
    innerBuilder.connect(&innerSw, 0, &innerLed, 0);
    const QString innerPath = dir.path() + "/linear_inner.panda";
    QCOMPARE(innerWorkspace.save(innerPath), WorkSpace::SaveOutcome::Saved);
    QFile innerFile(innerPath);
    QVERIFY(innerFile.open(QIODevice::ReadOnly));
    QMap<QString, QByteArray> blobRegistry;
    blobRegistry["linear_inner"] = innerFile.readAll();

    // The IC's element: no properties, one input and one output, no appearances, then its blob's name
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream << QMap<QString, QVariant>();
    QMap<QString, QVariant> input;
    input["serialId"] = QVariant::fromValue<quint64>(1);
    writeStream << QList<QMap<QString, QVariant>>{input};
    QMap<QString, QVariant> output;
    output["serialId"] = QVariant::fromValue<quint64>(2);
    writeStream << QList<QMap<QString, QVariant>>{output};
    writeStream << QList<QMap<QString, QVariant>>{};
    QMap<QString, QVariant> icMap;
    icMap["name"] = QStringLiteral("linear_inner");
    writeStream << icMap;

    IC ic;
    {
        QHash<quint64, Port *> portMap;
        SerializationContext context = {portMap, FormatRev::current, SerializationPurpose::PortableFile, dir.path(), {}, 1, &blobRegistry};
        QDataStream readStream(data);
        ic.load(readStream, context);
        QCOMPARE(readStream.status(), QDataStream::Ok);
    }
    QCOMPARE(ic.inputSize(), 1);
    QCOMPARE(ic.outputSize(), 1);

    // A port map of the IC's two keys and n others, and the context that loads into it
    struct Map {
        std::vector<std::unique_ptr<InputPort>> otherPorts;
        QHash<quint64, Port *> portMap;
        int others = 0;
    };
    const auto makeMap = [](const int others) {
        auto map = std::make_unique<Map>();
        map->others = others;
        for (int i = 0; i < others; ++i) {
            map->otherPorts.push_back(std::make_unique<InputPort>());
            map->portMap.insert(static_cast<quint64>(1000 + i), map->otherPorts.back().get());
        }
        return map;
    };
    const auto smallMap = makeMap(250);
    const auto largeMap = makeMap(64000);
    // Twenty reloads into the map, or 0 if one lost the IC's keys
    const auto reloadTime = [&](Map &map) {
        SerializationContext context = {map.portMap, FormatRev::current, SerializationPurpose::PortableFile, dir.path(), {}, 1, &blobRegistry};
        TestUtils::ThreadCpuTimer timer;
        timer.start();
        for (int reload = 0; reload < 20; ++reload) {
            QDataStream readStream(data);
            ic.load(readStream, context);
        }
        const qint64 elapsed = timer.elapsed();
        const bool kept = (map.portMap.value(1) == ic.inputs().at(0)) && (map.portMap.value(2) == ic.outputs().at(0))
                       && (map.portMap.size() == map.others + 2);
        return kept ? elapsed : qint64{0};
    };

    qint64 small = std::numeric_limits<qint64>::max();
    qint64 large = std::numeric_limits<qint64>::max();
    for (int run = 0; run < 9; ++run) {
        const qint64 smallRun = reloadTime(*smallMap);
        const qint64 largeRun = reloadTime(*largeMap);
        if ((smallRun == 0) || (largeRun == 0)) {
            small = large = 0;
            break;
        }
        small = std::min(small, smallRun);
        large = std::min(large, largeRun);
    }
    QVERIFY2((small > 0) && (large > 0), "a reload lost its ports' keys");
    const double growth = static_cast<double>(large) / static_cast<double>(small);
    QVERIFY2(growth < 10.0, qPrintable(QString("reloading an IC took %1 times as long among 256 times the ports").arg(growth)));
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

void TestICUnit::testPreviewOfAnOversizedDefinitionIsNotReadAgain()
{
    // A definition past the popup's element limit has no preview, and the hover does not read the definition again to
    // find that out. Each read of a definition logs once, under the deserializer's category, so the count of those
    // messages is the count of reads; the load's own read is counted first as a control.
    QTemporaryDir subDir;
    QVERIFY(subDir.isValid());
    WorkSpace subWorkspace;
    for (int i = 0; i <= ICPreviewPopup::MaxElementCount; ++i) {
        subWorkspace.scene()->addItem(ElementFactory::buildElement(ElementType::And));
    }
    const QString subPath = subDir.path() + "/oversized_preview_probe.panda";
    QCOMPARE(subWorkspace.save(subPath), WorkSpace::SaveOutcome::Saved);

    static int reads = 0;
    QLoggingCategory::setFilterRules(QStringLiteral("0.debug=true"));
    const QtMessageHandler previous =
        qInstallMessageHandler([](QtMsgType, const QMessageLogContext &, const QString &message) {
            if (message == QStringLiteral("Finished deserializing.")) {
                ++reads;
            }
        });

    auto ic = std::make_unique<IC>();
    reads = 0;
    ic->loadFile(subPath, subDir.path());
    const int readsByLoad = reads;
    reads = 0;
    const QPixmap preview = ic->preview();
    const int readsByPreview = reads;

    qInstallMessageHandler(previous);
    QLoggingCategory::setFilterRules(QString());

    QVERIFY2(readsByLoad > 0, "the load's read of the definition is counted");
    QVERIFY2(preview.isNull(), "a definition past the element limit renders no preview");
    QCOMPARE(readsByPreview, 0);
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
    Element bigSw1{ElementType::InputSwitch};
    Element bigSw2{ElementType::InputSwitch};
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

namespace TestICHoverHelpers {

/// Adds to \a workspace an IC of a switch and an LED, saved in \a dir, at \a pos.
IC *hoverProbe(WorkSpace &workspace, const QTemporaryDir &dir, const QPointF &pos = {})
{
    const QString path = dir.path() + "/hover_probe.panda";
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

/// Sends \a scene a mouse move to \a scenePos, at the screen point of the same coordinates, with \a buttons down.
void moveTo(Scene *scene, const QPointF &scenePos, const Qt::MouseButtons buttons = Qt::NoButton)
{
    QGraphicsSceneMouseEvent event(QEvent::GraphicsSceneMouseMove);
    event.setScenePos(scenePos);
    event.setScreenPos(scenePos.toPoint());
    event.setButtons(buttons);
    QCoreApplication::sendEvent(scene, &event);
}

/// The middle of \a ic's body, away from its ports, in scene coordinates.
QPointF bodyOf(const IC &ic)
{
    return ic.mapToScene(ic.boundingRect().center());
}

} // namespace TestICHoverHelpers

void TestICUnit::testHoverOverTheBodyAsksForAPreviewAndFollowsThePointer()
{
    // The pointer coming over an IC's body asks for its preview there, a move over it follows the pointer, and leaving
    // it hides the preview
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    auto *scene = workspace.scene();
    IC *ic = TestICHoverHelpers::hoverProbe(workspace, dir);
    QVERIFY(ic);
    QSignalSpy shown(scene, &Scene::icPreviewRequested);
    QSignalSpy moved(scene, &Scene::icPreviewMoved);
    QSignalSpy hidden(scene, &Scene::icPreviewHideRequested);
    const QPointF body = TestICHoverHelpers::bodyOf(*ic);
    QVERIFY(!ic->isCursorOverPort(ic->mapFromScene(body)));

    TestICHoverHelpers::moveTo(scene, body);
    QCOMPARE(shown.count(), 1);
    QCOMPARE(qvariant_cast<IC *>(shown.constFirst().at(0)), ic);
    QCOMPARE(shown.constFirst().at(1).toPoint(), body.toPoint());

    const QPointF further = body + QPointF(1, 1);
    TestICHoverHelpers::moveTo(scene, further);
    QCOMPARE(shown.count(), 1);
    QCOMPARE(qvariant_cast<IC *>(moved.constLast().at(0)), ic);
    QCOMPARE(moved.constLast().at(1).toPoint(), further.toPoint());
    QCOMPARE(hidden.count(), 0);

    TestICHoverHelpers::moveTo(scene, ic->sceneBoundingRect().bottomRight() + QPointF(100, 100));
    QCOMPARE(hidden.count(), 1);
    TestICHoverHelpers::moveTo(scene, ic->sceneBoundingRect().bottomRight() + QPointF(120, 120));
    QCOMPARE(hidden.count(), 1);
}

void TestICUnit::testHoverFromOneICToAnotherHidesTheFirst()
{
    // Going straight from one IC to another hides the first one's preview and asks for the second one's
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    auto *scene = workspace.scene();
    IC *first = TestICHoverHelpers::hoverProbe(workspace, dir);
    QVERIFY(first);
    IC *second = TestICHoverHelpers::hoverProbe(workspace, dir, first->pos() + QPointF(first->boundingRect().width() / 2, 0));
    QVERIFY(second);
    QSignalSpy shown(scene, &Scene::icPreviewRequested);
    QSignalSpy hidden(scene, &Scene::icPreviewHideRequested);

    TestICHoverHelpers::moveTo(scene, TestICHoverHelpers::bodyOf(*first) - QPointF(first->boundingRect().width() / 4, 0));
    TestICHoverHelpers::moveTo(scene, TestICHoverHelpers::bodyOf(*second));
    QCOMPARE(shown.count(), 2);
    QCOMPARE(qvariant_cast<IC *>(shown.constLast().at(0)), second);
    QCOMPARE(hidden.count(), 1);
}

void TestICUnit::testHoverLooksThroughOtherElementsToAnIC()
{
    // Only an IC takes the hover: another element under the pointer asks for no preview, and one over an IC's body
    // leaves the hover to the IC, as Qt's dispatch skipped the items that took no hover events
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    auto *scene = workspace.scene();
    IC *ic = TestICHoverHelpers::hoverProbe(workspace, dir);
    QVERIFY(ic);
    auto *other = ElementFactory::buildElement(ElementType::InputSwitch);
    scene->addItem(other);
    other->setPos(ic->sceneBoundingRect().bottomRight() + QPointF(200, 200));
    QSignalSpy shown(scene, &Scene::icPreviewRequested);

    TestICHoverHelpers::moveTo(scene, other->sceneBoundingRect().center());
    QCOMPARE(shown.count(), 0);

    const QPointF body = TestICHoverHelpers::bodyOf(*ic);
    other->setZValue(ic->zValue() + 1);
    other->setPos(other->pos() + (body - other->sceneBoundingRect().center()));
    QCOMPARE(scene->items(body, Qt::IntersectsItemShape, Qt::DescendingOrder).constFirst(), other);
    TestICHoverHelpers::moveTo(scene, body);
    QCOMPARE(shown.count(), 1);
    QCOMPARE(qvariant_cast<IC *>(shown.constFirst().at(0)), ic);
}

void TestICUnit::testHoverWaitsWhileAButtonIsDown()
{
    // Qt hovers nothing while a button is down and nothing holds the mouse, as in a rubber-band selection
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    auto *scene = workspace.scene();
    IC *ic = TestICHoverHelpers::hoverProbe(workspace, dir);
    QVERIFY(ic);
    QSignalSpy shown(scene, &Scene::icPreviewRequested);

    TestICHoverHelpers::moveTo(scene, TestICHoverHelpers::bodyOf(*ic), Qt::LeftButton);
    QCOMPARE(shown.count(), 0);
    TestICHoverHelpers::moveTo(scene, TestICHoverHelpers::bodyOf(*ic));
    QCOMPARE(shown.count(), 1);
}

void TestICUnit::testAPressOverAnICHoversIt()
{
    // A press while nothing holds the mouse hovers what is under the pointer first, as a move would, and the release
    // of the last button of the IC holding the mouse hovers again
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    auto *scene = workspace.scene();
    IC *ic = TestICHoverHelpers::hoverProbe(workspace, dir);
    QVERIFY(ic);
    QSignalSpy shown(scene, &Scene::icPreviewRequested);
    QSignalSpy moved(scene, &Scene::icPreviewMoved);

    const QPointF body = TestICHoverHelpers::bodyOf(*ic);
    QGraphicsSceneMouseEvent press(QEvent::GraphicsSceneMousePress);
    press.setScenePos(body);
    press.setScreenPos(body.toPoint());
    press.setButton(Qt::LeftButton);
    press.setButtons(Qt::LeftButton);
    QCoreApplication::sendEvent(scene, &press);
    QCOMPARE(shown.count(), 1);
    QCOMPARE(qvariant_cast<IC *>(shown.constFirst().at(0)), ic);
    QCOMPARE(moved.count(), 1);
    QCOMPARE(scene->mouseGrabberItem(), ic);

    QGraphicsSceneMouseEvent release(QEvent::GraphicsSceneMouseRelease);
    release.setScenePos(body);
    release.setScreenPos(body.toPoint());
    release.setButton(Qt::LeftButton);
    release.setButtons(Qt::NoButton);
    QCoreApplication::sendEvent(scene, &release);
    QCOMPARE(shown.count(), 1);
    QCOMPARE(moved.count(), 2);
}

void TestICUnit::testLeavingTheViewHidesThePreview()
{
    // The pointer leaving the view leaves every hovered item: the preview hides, and coming back asks for it again
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    auto *scene = workspace.scene();
    IC *ic = TestICHoverHelpers::hoverProbe(workspace, dir);
    QVERIFY(ic);
    QGraphicsView view(scene);
    QSignalSpy shown(scene, &Scene::icPreviewRequested);
    QSignalSpy hidden(scene, &Scene::icPreviewHideRequested);
    TestICHoverHelpers::moveTo(scene, TestICHoverHelpers::bodyOf(*ic));

    QGraphicsSceneEvent leave(QEvent::GraphicsSceneLeave);
    leave.setWidget(view.viewport());
    QCoreApplication::sendEvent(scene, &leave);
    QCOMPARE(hidden.count(), 1);

    TestICHoverHelpers::moveTo(scene, TestICHoverHelpers::bodyOf(*ic));
    QCOMPARE(shown.count(), 2);
}

void TestICUnit::testARemovedICIsForgottenWithoutAHide()
{
    // An IC that leaves the scene while hovered, as a deletion takes it, is forgotten without a hide, as Qt's hover
    // items forget it: the pointer moving on over where it was hides nothing
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    WorkSpace workspace;
    auto *scene = workspace.scene();
    IC *ic = TestICHoverHelpers::hoverProbe(workspace, dir);
    QVERIFY(ic);
    QSignalSpy hidden(scene, &Scene::icPreviewHideRequested);
    const QPointF body = TestICHoverHelpers::bodyOf(*ic);
    TestICHoverHelpers::moveTo(scene, body);

    scene->removeItem(ic);
    const std::unique_ptr<IC> removed(ic);
    QCOMPARE(hidden.count(), 0);
    TestICHoverHelpers::moveTo(scene, body + QPointF(1, 1));
    QCOMPARE(hidden.count(), 0);
}

void TestICUnit::testHoverOverPortRequestsPreviewHide()
{
    // isCursorOverPort() checks the hover position against each port's own small circular
    // shape; the IC's own hover handlers must request the preview be hidden (not shown) while
    // hovering directly over a pin, since the ports are child items that don't themselves
    // consume hover events -- the IC receives them even over the pins.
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

    QSignalSpy hideSpy(workspace.scene(), &Scene::icPreviewHideRequested);
    QSignalSpy showSpy(workspace.scene(), &Scene::icPreviewRequested);

    QGraphicsSceneHoverEvent enterEvent(QEvent::GraphicsSceneHoverEnter);
    enterEvent.setPos(ic->inputPort(0)->pos()); // IC-local position exactly at the port's own origin
    enterEvent.setScenePos(ic->mapToScene(ic->inputPort(0)->pos()));
    QCoreApplication::sendEvent(workspace.scene(), &enterEvent);

    // QGraphicsScene synthesizes an immediate hoverMove alongside hoverEnter, so both handlers'
    // "over port" branches (hoverEnterEvent's and hoverMoveEvent's) may already have fired once
    // each from this single dispatch -- assert at least one hide, never a show.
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

void TestICUnit::testAFileWithoutAnOrderGivesAMultiPortElementsPinsInPortOrder()
{
    // A file without an order gives its pins by position, and the pins of one element in port order, as master's proxy
    // nodes do. An InputRotary's outputs sit around its dial, so their own positions are not in port order: the order
    // must not follow them
    WorkSpace subWorkspace;
    CircuitBuilder subBuilder(subWorkspace.scene());
    Element rotary{ElementType::InputRotary};
    rotary.setOutputSize(4);
    subBuilder.add(&rotary);

    const auto pins = PinOrder::ordered(PinOrder::pinsOf(QVector<Element *>{&rotary}, true), {});
    QCOMPARE(pins.size(), static_cast<qsizetype>(4));
    for (qsizetype i = 0; i < pins.size(); ++i) {
        QCOMPARE(pins.at(i).port, rotary.outputPort(static_cast<int>(i)));
    }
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
