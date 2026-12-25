// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Elements/TestElementPictures.h"

#include <algorithm>
#include <cstddef>
#include <limits>
#include <memory>
#include <vector>

#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QHash>
#include <QImage>
#include <QPainter>
#include <QPixmap>
#include <QScopeGuard>
#include <QSize>
#include <QTemporaryDir>
#include <QTest>

#include "App/Core/Common.h"
#include "App/Core/ThemeManager.h"
#include "App/Element/ElementAppearance.h"
#include "App/Element/ElementFactory.h"
#include "App/Presentation/ElementPictures.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/TestUtils.h"

namespace ElementPicturesTestDetail {

/// Writes a picture of \a size, all of one colour, to \a path as a PNG, whatever its name; false if it does not get
/// written.
bool writeImage(const QString &path, const QSize size)
{
    QPixmap picture(size);
    picture.fill(Qt::darkCyan);
    return picture.save(path, "PNG");
}

/// Writes an SVG of \a side by \a side that holds \a shapes to \a path; returns its size in bytes, or 0 if it does
/// not get written.
qsizetype writeSvg(const QString &path, const int side, const QByteArray &shapes)
{
    const QByteArray length = QByteArray::number(side);
    const QByteArray svg = R"(<svg xmlns="http://www.w3.org/2000/svg" width=")" + length + R"(" height=")" + length
        + "\">" + shapes + "</svg>";
    QFile file(path);
    return (file.open(QIODevice::WriteOnly) && (file.write(svg) == svg.size())) ? svg.size() : 0;
}

/// The size of the picture \a element shows, none if it shows none.
QSize shownSize(const Element &element)
{
    const PictureVariant *variant = ElementPictures::instance().shown(element, Theme::Light);
    return variant ? variant->pixmap.size() : QSize();
}

/// Whether \a element shows a picture of \a size and has a body to match, turning about its centre.
bool shows(const Element &element, const QSize size)
{
    const BodyShape &body = element.body();
    return (shownSize(element) == size) && (body.body.size() == size)
        && (element.transformOriginPoint() == body.centre);
}

} // namespace ElementPicturesTestDetail

void TestElementPictures::testAFileIsLoadedOnceForAllItsElements()
{
    using namespace ElementPicturesTestDetail;
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("mine.png");
    QVERIFY(writeImage(path, {80, 72}));

    // Of whatever type
    Element gate{ElementType::And};
    Element input{ElementType::InputSwitch};
    gate.setAppearance(false, path);
    input.setAppearance(false, path);
    QCOMPARE(shownSize(gate), QSize(80, 72));
    QVERIFY(gate.appearance().picture(0) == input.appearance().picture(0));
    QCOMPARE(ElementPictures::instance().shown(gate, Theme::Light), ElementPictures::instance().shown(input, Theme::Light));
}

void TestElementPictures::testEveryElementShowsTheFileAsLastLoaded()
{
    using namespace ElementPicturesTestDetail;
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("edited.png");
    const QString another = dir.filePath("another.png");
    QVERIFY(writeImage(path, {40, 40}) && writeImage(another, {48, 48}));
    Element first{ElementType::InputSwitch};
    first.setAppearance(false, path);
    Element bystander{ElementType::InputSwitch};
    bystander.setAppearance(false, another);
    QVERIFY(shows(first, {40, 40}));

    // Edited in another program, it is read again as another element is given it
    QVERIFY(QFile::remove(path) && writeImage(path, {100, 60}));
    QVERIFY(shows(first, {40, 40}));
    Element second{ElementType::InputSwitch};
    second.setAppearance(false, path);
    for (const Element *element : {&first, &second}) {
        QVERIFY(shows(*element, {100, 60}));
    }
    QCOMPARE(first.appearance().picture(0), second.appearance().picture(0));
    QVERIFY(shows(bystander, {48, 48}));

    // The slot that is not shown takes the new one too
    QVERIFY(QFile::remove(path) && writeImage(path, {80, 120}));
    Element third{ElementType::InputSwitch};
    third.setAppearanceAt(1, path);
    QCOMPARE(third.appearance().picture(1), first.appearance().picture(0));
    QVERIFY(shows(first, {80, 120}));
}

void TestElementPictures::testAFileGoneIsTheDefaultForEveryElement()
{
    using namespace ElementPicturesTestDetail;
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("removed.png");
    QVERIFY(writeImage(path, {100, 60}));
    const Element plain{ElementType::InputSwitch};
    Element first{ElementType::InputSwitch};
    first.setAppearance(false, path);

    QVERIFY(QFile::remove(path));
    Element second{ElementType::InputSwitch};
    second.setAppearance(false, path);
    for (const Element *element : {&first, &second}) {
        QVERIFY(shows(*element, shownSize(plain)));
        QCOMPARE(element->appearance().picture(0), plain.appearance().picture(0));
        QCOMPARE(element->appearance().alternativeAppearances().at(0), path);
        QVERIFY_THROWS_EXCEPTION(Pandaception, element->appearance().reportFailedPicture());
    }

    QVERIFY(writeImage(path, {100, 60}));
    Element third{ElementType::InputSwitch};
    third.setAppearance(false, path);
    for (const Element *element : {&first, &second, &third}) {
        QVERIFY(shows(*element, {100, 60}));
        element->appearance().reportFailedPicture();
    }
}

void TestElementPictures::testOnlyElementsShowingAFileAreKeptByIt()
{
    using namespace ElementPicturesTestDetail;
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("kept.png");
    QVERIFY(writeImage(path, {40, 40}));
    const auto showing = [&path] { return ElementAppearance::countShowing(path); };

    Element first{ElementType::InputSwitch};
    QCOMPARE(ElementAppearance::countShowing(first.appearance().picturePath(0)), 0);
    {
        Element second{ElementType::InputSwitch};
        first.setAppearance(false, path);
        second.setAppearanceAt(0, path);
        second.setAppearanceAt(1, path);
        QCOMPARE(showing(), 2);
        // Until none of its slots does
        second.setAppearanceAt(0, {});
        QCOMPARE(showing(), 2);
        second.setAppearanceAt(1, {});
        QCOMPARE(showing(), 1);
        second.setAppearanceAt(1, path);
        QCOMPARE(showing(), 2);
    }
    // One destroyed is not told of a new version, which ASan would report
    QCOMPARE(showing(), 1);
    QVERIFY(QFile::remove(path) && writeImage(path, {100, 60}));
    Element third{ElementType::InputSwitch};
    third.setAppearance(false, path);
    QVERIFY(shows(first, {100, 60}));

    first.setAppearance(true, {});
    third.setAppearance(true, {});
    QCOMPARE(showing(), 0);
}

void TestElementPictures::testAnElementLeavesAFileInConstantTime()
{
    // As a scene of elements with one custom picture is closed. The time each takes to go, among many against among
    // few, the best of several runs: the same, where looking for it among the others would take 60 times as much
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("popular.png");
    QVERIFY(ElementPicturesTestDetail::writeImage(path, {40, 40}));
    const auto timeEach = [&path](const std::size_t count) {
        std::vector<std::unique_ptr<Element>> elements(count);
        for (auto &element : elements) {
            element = std::make_unique<Element>(ElementType::InputSwitch);
            element->setAppearance(false, path);
        }
        TestUtils::ThreadCpuTimer timer;
        timer.start();
        elements.clear();
        return static_cast<double>(std::max<qint64>(timer.elapsed(), 1)) / static_cast<double>(count);
    };

    double few = std::numeric_limits<double>::max();
    double many = few;
    for (int run = 0; run < 5; ++run) {
        few = std::min(few, timeEach(200));
        many = std::min(many, timeEach(12000));
    }
    QVERIFY2(many < few * 8, qPrintable(QString("%1 each among few, %2 among many").arg(few).arg(many)));
}

void TestElementPictures::testTurningAnElementDoesNotNeedItsFile()
{
    using namespace ElementPicturesTestDetail;
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("letter.svg");
    QVERIFY(writeSvg(path, 64, R"(<text x="20" y="40" font-size="30">R</text>)") > 0);
    Element gate{ElementType::And};
    gate.setAppearance(false, path);
    QVERIFY(!ElementPictures::instance().shown(gate, Theme::Light)->oriented);

    QVERIFY(QFile::remove(path));
    gate.setRotation(90);
    const PictureVariant *turned = ElementPictures::instance().shown(gate, Theme::Light);
    QVERIFY(turned && turned->renderer);
    QVERIFY(turned->oriented);
}

void TestElementPictures::testAnotherFormatNamedSvgIsDrawnFromItsRaster()
{
    // QPixmap goes by a file's content and reads this one, a PNG; QSvgRenderer cannot. A comment in it holds a label's
    // tag, so it is taken for a picture whose labels turn, and every orientation has to fall back
    using namespace ElementPicturesTestDetail;
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("photo.svg");
    QImage photo(48, 40, QImage::Format_RGB32);
    photo.fill(Qt::blue);
    photo.setText("Description", "<text>caption</text>");
    QVERIFY(photo.save(path, "PNG"));

    Element gate{ElementType::And};
    gate.setAppearance(false, path);
    for (const int angle : {0, 90, 215}) {
        gate.setRotation(angle);
        const PictureVariant *variant = ElementPictures::instance().shown(gate, Theme::Light);
        QVERIFY(variant != nullptr);
        QVERIFY(!variant->renderer);
        QVERIFY(!variant->oriented);

        QImage canvas(photo.size(), QImage::Format_RGB32);
        canvas.fill(Qt::white);
        QPainter painter(&canvas);
        ElementPictures::draw(painter, *variant);
        painter.end();
        QCOMPARE(canvas, photo.convertToFormat(QImage::Format_RGB32));
    }
}

void TestElementPictures::testTheVariantsLeastRecentlyShownGoPastTheBudget()
{
    // Turned, this picture has a raster of one megabyte, and it is shown at more than twice as many angles as fit
    using namespace ElementPicturesTestDetail;
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("large.svg");
    const qsizetype sourceSize = writeSvg(path, 512, R"(<text x="9" y="99" font-size="50">Q</text>)");
    QVERIFY(sourceSize > 0);
    Element gate{ElementType::And};
    gate.setAppearance(false, path);
    const PictureId id = gate.appearance().picture(0).value();
    const auto showAt = [&gate](const int angle) {
        gate.setRotation(angle);
        return ElementPictures::instance().shown(gate, Theme::Light)->renderer;
    };

    // Each variant is charged its raster, of four bytes a pixel, and the tree its renderer parsed
    const qsizetype upright = ElementPictures::variantBytes(id);
    const auto first = showAt(1);
    QCOMPARE(ElementPictures::variantBytes(id), upright + 4 * 512 * 512 + sourceSize * 8 / 3);

    // One angle is shown between all the others, so it is never the least recent. Holding both renderers keeps a new
    // one from taking the address of one dropped
    const auto favourite = showAt(2);
    constexpr int angles = 2 * ElementPictures::variantBudget / (4 * 512 * 512) + 5;
    for (int angle = 3; angle < angles; ++angle) {
        QVERIFY(showAt(angle) != nullptr);
        QCOMPARE(showAt(2), favourite);
        QVERIFY(ElementPictures::variantBytes() <= ElementPictures::variantBudget);
    }
    QVERIFY(ElementPictures::variantBytes(id) > ElementPictures::variantBudget / 2);

    // The first angle's went long ago, and is built anew in the place of another
    const qsizetype count = ElementPictures::variantCount(id);
    const auto rebuilt = showAt(1);
    QVERIFY(rebuilt != nullptr);
    QVERIFY(rebuilt != first);
    QVERIFY(ElementPictures::instance().shown(gate, Theme::Light)->oriented);
    QCOMPARE(ElementPictures::variantCount(id), count);
}

void TestElementPictures::testAPictureLargerThanTheBudgetIsShown()
{
    // One turned raster takes more than the budget: it is kept nonetheless, alone, until another is shown
    using namespace ElementPicturesTestDetail;
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("huge.svg");
    constexpr int side = 2200;
    static_assert(side * side * 4 > ElementPictures::variantBudget);
    QVERIFY(writeSvg(path, side, R"(<text x="9" y="99" font-size="50">Q</text>)") > 0);
    Element gate{ElementType::And};
    gate.setAppearance(false, path);
    gate.setRotation(90);

    const PictureId id = gate.appearance().picture(0).value();
    QVERIFY(ElementPictures::instance().shown(gate, Theme::Light) != nullptr);
    QCOMPARE(shownSize(gate), QSize(side, side));
    QCOMPARE(ElementPictures::variantCount(id), 1);
    QCOMPARE(ElementPictures::variantBytes(), ElementPictures::variantBudget);
}

void TestElementPictures::testAPictureWithoutLabelsIsTheSameInEveryOrientation()
{
    // The gate's transform turns the whole picture, so nothing in it has to be drawn again
    using namespace ElementPicturesTestDetail;
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("arrow.svg");
    QVERIFY(writeSvg(path, 64, R"(<path d="M8 32 H56 L40 16"/>)") > 0);
    Element gate{ElementType::And};
    gate.setAppearance(false, path);
    const auto renderer = ElementPictures::instance().shown(gate, Theme::Light)->renderer;
    QVERIFY(renderer != nullptr);

    gate.setRotation(135);
    QCOMPARE(ElementPictures::instance().shown(gate, Theme::Light)->renderer, renderer);
    gate.setFlippedX(true);
    QCOMPARE(ElementPictures::instance().shown(gate, Theme::Light)->renderer, renderer);
    gate.setFlippedY(true);
    QCOMPARE(ElementPictures::instance().shown(gate, Theme::Light)->renderer, renderer);
    QVERIFY(!ElementPictures::instance().shown(gate, Theme::Light)->oriented);
    QCOMPARE(ElementPictures::variantCount(gate.appearance().picture(0).value()), 1);
}

void TestElementPictures::testTheEditorsOrientationsOfEveryBundledPictureFitTheBudget()
{
    // Turning and flipping in the editor gives sixteen orientations: with every bundled picture shown in all of them,
    // none is dropped. What takes room from them is a custom picture, or an angle only MCP can set
    QHash<PictureId, bool> labelled;
    Element gate{ElementType::And};
    QDirIterator files(":/Components", {"*.png", "*.svg"}, QDir::Files, QDirIterator::Subdirectories);
    while (files.hasNext()) {
        const QString path = files.next();
        gate.setAppearance(false, path);
        const auto id = gate.appearance().picture(0);
        QVERIFY2(id.has_value(), qPrintable(path));
        for (int orientation = 0; orientation < 16; ++orientation) {
            gate.setRotation(90 * (orientation / 4));
            gate.setFlippedX((orientation & 1) != 0);
            gate.setFlippedY((orientation & 2) != 0);
            const PictureVariant *variant = ElementPictures::instance().shown(gate, Theme::Light);
            QVERIFY2(variant != nullptr, qPrintable(path));
            labelled[*id] = labelled.value(*id) || variant->oriented;
        }
    }

    QVERIFY(labelled.size() > 50);
    QVERIFY(labelled.values().contains(true));
    qsizetype bytes = 0;
    for (auto it = labelled.cbegin(); it != labelled.cend(); ++it) {
        QCOMPARE(ElementPictures::variantCount(it.key()), it.value() ? 16 : 1);
        bytes += ElementPictures::variantBytes(it.key());
    }
    QVERIFY2(bytes <= ElementPictures::variantBudget, qPrintable(QString::number(bytes)));
}

void TestElementPictures::testAStateShowsTheSecondSlot_data()
{
    QTest::addColumn<ElementType>("type");
    QTest::addColumn<ParamId>("state");
    QTest::newRow("a button's level") << ElementType::InputButton << ParamId::On;
    QTest::newRow("a switch's level") << ElementType::InputSwitch << ParamId::On;
    QTest::newRow("a clock's level") << ElementType::Clock << ParamId::On;
    QTest::newRow("a buzzer playing") << ElementType::Buzzer << ParamId::Playing;
    QTest::newRow("an audio box playing") << ElementType::AudioBox << ParamId::Playing;
}

void TestElementPictures::testAStateShowsTheSecondSlot()
{
    // The second slot's picture is of a size no built-in one has, and each change of state brings its body with it
    using namespace ElementPicturesTestDetail;
    QFETCH(ElementType, type);
    QFETCH(ParamId, state);
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("second.png");
    const QSize second(72, 104);
    QVERIFY(writeImage(path, second));

    const std::unique_ptr<Element> element(ElementFactory::buildElement(type));
    element->setParam(state, false);
    const QSize first = shownSize(*element);
    QVERIFY(first.isValid() && (first != second));
    element->setAppearanceAt(1, path);
    QVERIFY(shows(*element, first));

    element->setParam(state, true);
    QVERIFY(shows(*element, second));
    element->setParam(state, false);
    QVERIFY(shows(*element, first));
}

void TestElementPictures::testAnLedShowsItsInputsAsItRefreshes()
{
    // A simulation step can change an input many times; the LED shows what it is at the refresh that follows
    using namespace ElementPicturesTestDetail;
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("white.png");
    const QSize lit(72, 104);
    QVERIFY(writeImage(path, lit));

    Element led{ElementType::Led};
    const QSize dark = shownSize(led);
    led.setAppearanceAt(1, path);
    led.inputPort()->setStatus(Status::Active);
    QVERIFY(shows(led, dark));
    led.refresh();
    QVERIFY(shows(led, lit));

    led.inputPort()->setStatus(Status::Inactive);
    QVERIFY(shows(led, lit));
    led.refresh();
    QVERIFY(shows(led, dark));
}

void TestElementPictures::testASlotWhosePictureDoesNotLoadShowsItsOwnDefault()
{
    // The second slot falls back to the second default, and still names the file it was given
    const QString gone = "/no/such/folder/on.png";
    const Element plain{ElementType::InputSwitch};
    Element custom{ElementType::InputSwitch};
    custom.setAppearanceAt(1, gone);

    const ElementAppearance &appearance = custom.appearance();
    QCOMPARE(appearance.alternativeAppearances().at(1), gone);
    QCOMPARE(appearance.picturePath(1), plain.appearance().defaultAppearances().at(1));
    QVERIFY(appearance.picture(1).has_value());
    QCOMPARE(appearance.picture(1), plain.appearance().picture(1));
    QVERIFY(appearance.picture(1) != appearance.picture(0));
}

void TestElementPictures::testTheTwoThemesPicturesAreAlikeInSizeAndLabels()
{
    // An element's body is measured on the picture for Light and drawn with either, and its key says whether the one for
    // Light has labels
    QStringList themed;
    for (QDirIterator files(":/Components", QDir::Files, QDirIterator::Subdirectories); files.hasNext();) {
        const QString path = files.next();
        const QString dark = ElementPictures::themed(path, Theme::Dark);
        if (dark != path) {
            themed.append(path);
            QVERIFY2(!QPixmap(path).isNull(), qPrintable(path));
            QVERIFY2(QPixmap(path).size() == QPixmap(dark).size(), qPrintable(path));
            const auto inLight = ElementPictures::instance().load(path);
            const auto inDark = ElementPictures::instance().load(dark);
            QVERIFY2(inLight && inDark, qPrintable(path));
            QVERIFY2(ElementPictures::isLabelled(*inLight) == ElementPictures::isLabelled(*inDark), qPrintable(path));
        }
    }
    // The latches' and the flip-flops'
    QVERIFY2(themed.size() >= 6, qPrintable(themed.join(' ')));
}

void TestElementPictures::testOnlyABuiltInPictureWithADarkSiblingIsThemed()
{
    const QString latch = ":/Components/Memory/Light/SR-latch.svg";
    QCOMPARE(ElementPictures::themed(latch, Theme::Dark), ":/Components/Memory/Dark/SR-latch.svg");
    QCOMPARE(ElementPictures::themed(latch, Theme::Light), latch);
    QCOMPARE(ElementPictures::themed(latch, Theme::System), latch);

    // One in no such folder, and one whose sibling does not exist
    for (const QString &path : {QString(":/Components/Logic/xor.svg"), QString(":/Components/Memory/Light/none.svg")}) {
        QCOMPARE(ElementPictures::themed(path, Theme::Dark), path);
    }

    // A user's file is what the user picked, whatever the folders around it are called
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString mine = dir.filePath("Light/mine.png");
    for (const char *folder : {"Light", "Dark"}) {
        QVERIFY(QDir(dir.path()).mkdir(folder));
        QVERIFY(ElementPicturesTestDetail::writeImage(dir.filePath(folder) + "/mine.png", {40, 40}));
    }
    QCOMPARE(ElementPictures::themed(mine, Theme::Dark), mine);
    Element gate{ElementType::And};
    gate.setAppearance(false, mine);
    const auto id = gate.appearance().picture(0);
    const PictureVariant *inLight = ElementPictures::instance().shown(gate, Theme::Light);
    QVERIFY(id.has_value() && (inLight != nullptr));
    QCOMPARE(ElementPictures::instance().shown(gate, Theme::Dark), inLight);
}

void TestElementPictures::testAPreviewIsOfTheThemeAskedFor()
{
    const QSize size(32, 32);
    const auto preview = [&size](const char *folder, const Theme theme) {
        const QString path = QString(":/Components/Memory/%1/T-flipflop.svg").arg(folder);
        return ElementPictures::preview(path, theme, size).toImage();
    };
    QVERIFY(!preview("Light", Theme::Light).isNull());
    QVERIFY(preview("Light", Theme::Light) != preview("Light", Theme::Dark));
    QCOMPARE(preview("Light", Theme::Dark), preview("Dark", Theme::Dark));
}

void TestElementPictures::testATypesPictureFollowsTheCurrentTheme()
{
    const auto restore = qScopeGuard([theme = ThemeManager::theme()] { ThemeManager::setTheme(theme); });
    const auto picture = [](const Theme theme) {
        ThemeManager::setTheme(theme);
        return ElementPictures::typePicture(ElementType::JKFlipFlop).toImage();
    };
    QCOMPARE(picture(Theme::Light), QPixmap(":/Components/Memory/Light/JK-flipflop.svg").toImage());
    QCOMPARE(picture(Theme::Dark), QPixmap(":/Components/Memory/Dark/JK-flipflop.svg").toImage());

    // An IC draws its own body, and no element is of an unknown type
    QVERIFY(ElementPictures::typePicture(ElementType::IC).isNull());
    QVERIFY(ElementPictures::typePicture(ElementType::Unknown).isNull());
}
