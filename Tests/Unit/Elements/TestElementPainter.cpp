// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Elements/TestElementPainter.h"

#include <functional>

#include <QImage>
#include <QPainter>
#include <QStyleOptionGraphicsItem>
#include <QTest>

#include "App/Core/ThemeManager.h"
#include "App/Element/Element.h"
#include "App/Presentation/ElementPainter.h"

namespace TestElementPainterDetail {

/// The attributes of \a theme, whichever is current.
ThemeAttributes attributes(const Theme theme)
{
    ThemeAttributes of;
    of.setTheme(theme);
    return of;
}

/// What \a paint draws over \a background, with room for an element at the origin and its ports.
QImage painted(const QColor &background, const std::function<void(QPainter &)> &paint)
{
    QImage image(100, 100, QImage::Format_RGB32);
    image.fill(background);
    QPainter painter(&image);
    painter.translate(18, 18);
    paint(painter);
    return image;
}

/// What ElementPainter draws of \a element in \a theme over \a background.
QImage painted(const Element &element, const Theme theme, const QColor &background = Qt::white)
{
    return painted(background, [&](QPainter &painter) { ElementPainter::paint(painter, element, attributes(theme)); });
}

} // namespace TestElementPainterDetail

void TestElementPainter::cleanup()
{
    ThemeManager::setTheme(Theme::Light);
}

void TestElementPainter::testTheSelectionIsBelowTheBody()
{
    // A pixel the same over white as over black is opaque: there the body hides what is below it, the selection too.
    // Where the body draws nothing, the selection shows
    using namespace TestElementPainterDetail;
    Element flipFlop{ElementType::JKFlipFlop};
    const QImage onWhite = painted(flipFlop, Theme::Light, Qt::white);
    const QImage onBlack = painted(flipFlop, Theme::Light, Qt::black);
    flipFlop.setSelected(true);
    const QImage selected = painted(flipFlop, Theme::Light, Qt::white);
    const QImage selectionAlone = painted(Qt::white, [&](QPainter &painter) {
        painter.fillRect(flipFlop.outlineRect(), attributes(Theme::Light).m_selectionBrush);
    });

    int opaque = 0;
    int clear = 0;
    // Inside the outline, past the selection's line and its rounded corners
    const QRect inside = flipFlop.outlineRect().toAlignedRect().translated(18, 18).marginsRemoved({6, 6, 6, 6});
    for (int y = inside.top(); y <= inside.bottom(); ++y) {
        for (int x = inside.left(); x <= inside.right(); ++x) {
            const QRgb white = onWhite.pixel(x, y);
            const QRgb black = onBlack.pixel(x, y);
            if (white == black) {
                ++opaque;
                QCOMPARE(selected.pixel(x, y), white);
            } else if ((white == qRgb(255, 255, 255)) && (black == qRgb(0, 0, 0))) {
                ++clear;
                QCOMPARE(selected.pixel(x, y), selectionAlone.pixel(x, y));
            }
        }
    }
    QVERIFY2((opaque > 0) && (clear > 0), qPrintable(QString("%1 opaque, %2 clear").arg(opaque).arg(clear)));
}

void TestElementPainter::testTheThemeHandedOverIsTheOneDrawnIn_data()
{
    QTest::addColumn<bool>("selected");
    QTest::newRow("a body") << false;
    QTest::newRow("a selected body") << true;
}

void TestElementPainter::testTheThemeHandedOverIsTheOneDrawnIn()
{
    using namespace TestElementPainterDetail;
    QFETCH(bool, selected);
    Element flipFlop{ElementType::JKFlipFlop};
    flipFlop.setSelected(selected);

    ThemeManager::setTheme(Theme::Light);
    const QImage light = painted(flipFlop, Theme::Light);
    ThemeManager::setTheme(Theme::Dark);
    const QImage dark = painted(flipFlop, Theme::Dark);
    QVERIFY(light != dark);

    // With the other theme current, each is drawn the same
    QCOMPARE(painted(flipFlop, Theme::Light), light);
    ThemeManager::setTheme(Theme::Light);
    QCOMPARE(painted(flipFlop, Theme::Dark), dark);
}

void TestElementPainter::testAnItemDrawsItselfInTheCurrentTheme()
{
    using namespace TestElementPainterDetail;
    for (const Theme theme : {Theme::Dark, Theme::Light}) {
        ThemeManager::setTheme(theme);
        Element flipFlop{ElementType::JKFlipFlop};
        for (const bool selected : {false, true}) {
            flipFlop.setSelected(selected);
            const QImage itself = painted(Qt::white, [&flipFlop](QPainter &painter) {
                const QStyleOptionGraphicsItem option;
                flipFlop.paint(&painter, &option, nullptr);
            });
            QCOMPARE(itself, painted(flipFlop, theme));
        }
    }
}
