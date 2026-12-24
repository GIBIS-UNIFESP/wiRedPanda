// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Elements/TestElementPictures.h"

#include <QDirIterator>
#include <QFile>
#include <QHash>
#include <QImage>
#include <QPainter>
#include <QPixmap>
#include <QSize>
#include <QTemporaryDir>
#include <QTest>

#include "App/Element/GraphicElements/And.h"
#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Presentation/ElementPictures.h"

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
    const PictureVariant *variant = ElementPictures::instance().shown(element);
    return variant ? variant->pixmap.size() : QSize();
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
    And gate;
    InputSwitch input;
    gate.setAppearance(false, path);
    input.setAppearance(false, path);
    QCOMPARE(shownSize(gate), QSize(80, 72));
    QVERIFY(gate.appearance().picture() == input.appearance().picture());
    QCOMPARE(ElementPictures::instance().shown(gate), ElementPictures::instance().shown(input));
}

void TestElementPictures::testAFileChangedOnDiskIsANewVersion()
{
    using namespace ElementPicturesTestDetail;
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("mine.png");
    QVERIFY(writeImage(path, {40, 40}));
    And early;
    early.setAppearance(false, path);
    QCOMPARE(shownSize(early), QSize(40, 40));

    // Another picture is saved over it: that is what it now holds for whoever loads it, and nothing changes for the
    // gate that has it already
    QVERIFY(writeImage(path, {100, 60}));
    And late;
    late.setAppearance(false, path);
    QCOMPARE(shownSize(late), QSize(100, 60));
    QCOMPARE(shownSize(early), QSize(40, 40));
}

void TestElementPictures::testTurningAnElementDoesNotNeedItsFile()
{
    using namespace ElementPicturesTestDetail;
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("letter.svg");
    QVERIFY(writeSvg(path, 64, R"(<text x="20" y="40" font-size="30">R</text>)") > 0);
    And gate;
    gate.setAppearance(false, path);
    QVERIFY(!ElementPictures::instance().shown(gate)->oriented);

    QVERIFY(QFile::remove(path));
    gate.setRotation(90);
    const PictureVariant *turned = ElementPictures::instance().shown(gate);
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

    And gate;
    gate.setAppearance(false, path);
    for (const int angle : {0, 90, 215}) {
        gate.setRotation(angle);
        const PictureVariant *variant = ElementPictures::instance().shown(gate);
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
    And gate;
    gate.setAppearance(false, path);
    const PictureId id = gate.appearance().picture().value();
    const auto showAt = [&gate](const int angle) {
        gate.setRotation(angle);
        return ElementPictures::instance().shown(gate)->renderer;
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
    QVERIFY(ElementPictures::instance().shown(gate)->oriented);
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
    And gate;
    gate.setAppearance(false, path);
    gate.setRotation(90);

    const PictureId id = gate.appearance().picture().value();
    QVERIFY(ElementPictures::instance().shown(gate) != nullptr);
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
    And gate;
    gate.setAppearance(false, path);
    const auto renderer = ElementPictures::instance().shown(gate)->renderer;
    QVERIFY(renderer != nullptr);

    gate.setRotation(135);
    QCOMPARE(ElementPictures::instance().shown(gate)->renderer, renderer);
    gate.setFlippedX(true);
    QCOMPARE(ElementPictures::instance().shown(gate)->renderer, renderer);
    gate.setFlippedY(true);
    QCOMPARE(ElementPictures::instance().shown(gate)->renderer, renderer);
    QVERIFY(!ElementPictures::instance().shown(gate)->oriented);
    QCOMPARE(ElementPictures::variantCount(gate.appearance().picture().value()), 1);
}

void TestElementPictures::testTheEditorsOrientationsOfEveryBundledPictureFitTheBudget()
{
    // Turning and flipping in the editor gives sixteen orientations: with every bundled picture shown in all of them,
    // none is dropped. What takes room from them is a custom picture, or an angle only MCP can set
    QHash<PictureId, bool> labelled;
    And gate;
    QDirIterator files(":/Components", {"*.png", "*.svg"}, QDir::Files, QDirIterator::Subdirectories);
    while (files.hasNext()) {
        const QString path = files.next();
        gate.setAppearance(false, path);
        const auto id = gate.appearance().picture();
        QVERIFY2(id.has_value(), qPrintable(path));
        for (int orientation = 0; orientation < 16; ++orientation) {
            gate.setRotation(90 * (orientation / 4));
            gate.setFlippedX((orientation & 1) != 0);
            gate.setFlippedY((orientation & 2) != 0);
            const PictureVariant *variant = ElementPictures::instance().shown(gate);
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
