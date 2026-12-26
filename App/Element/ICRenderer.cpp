// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/ICRenderer.h"

#include <cmath>

#include <QGraphicsScene>
#include <QPainter>
#include <QScopeGuard>
#include <QStyleOptionGraphicsItem>
#include <QSvgRenderer>

#include "App/Element/IC.h"
#include "App/Element/ICPreviewPopup.h"
#include "App/Wiring/Connection.h"

/// Shared, lazily-constructed vector renderer for the IC mascot logo — one per process, drawn
/// directly in drawBody() so the logo stays crisp at any zoom. GUI-thread only, like pixmapCache().
static QSvgRenderer &icLogoRenderer()
{
    static QSvgRenderer renderer(QStringLiteral(":/Components/Logic/ic-panda2.svg"));
    return renderer;
}

/// The body is narrower than the item by this much on each side, so that the port dots visually
/// overlap its border, matching the TruthTable and the physical DIP look.
static constexpr qreal kBodyInset = 7;

/// Height of the dark strip at the bottom edge of the body.
static constexpr qreal kShadowHeight = 3;

/// Turns \a painter about \a center so that what it draws there reads upright at any orientation
/// of \a ic: rotate outer, flip inner — the inverse of the item's Flip∘Rotate.
static void setUpright(const IC &ic, QPainter *painter, const QPointF &center)
{
    painter->translate(center);
    painter->rotate(-ic.rotation());
    painter->scale(ic.isFlippedX() ? -1 : 1, ic.isFlippedY() ? -1 : 1);
    painter->translate(-center);
}

void ICRenderer::generatePixmap(IC &ic)
{
    // The body is now drawn as vectors in drawBody()/paint(); m_pixmap is kept only so that the
    // base pixmapCenter()/boundingRect() have the right size (its image content is never displayed).
    // It must encompass both the 64×64 body and any ports that extend beyond it.
    const QSizeF boundsSize = ic.renderBodyBounds().size();

    // Defense-in-depth: a non-finite boundary port position makes this size NaN, and
    // QSizeF::toSize() asserts (!qIsNaN) on a NaN dimension → process abort.  The load-side
    // guards reject non-finite element position/rotation up front; skip regenerating the
    // sizing pixmap here for any other geometry source rather than crash.
    if (!std::isfinite(boundsSize.width()) || !std::isfinite(boundsSize.height())) {
        return;
    }

    QPixmap sizingPixmap(boundsSize.toSize());
    sizingPixmap.fill(Qt::transparent);
    ic.m_appearance.setRenderPixmap(sizingPixmap);
    ic.update();
}

void ICRenderer::drawBody(IC &ic, QPainter *painter)
{
    painter->save();
    painter->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform | QPainter::TextAntialiasing, true);
    // boundingRect()'s top-left may be negative when ports extend past the 64×64 body; align the
    // local origin with it so the body lands exactly where the old rasterised pixmap was blitted.
    painter->translate(ic.boundingRect().topLeft());
    // The body footprint is the (correctly-sized) m_pixmap rect — exactly the area the old raster
    // occupied — so the geometry is reproduced 1:1 at any zoom.
    const QRectF bounds(ic.pixmap().rect());

    const QColor bodyColor = ic.isEmbedded() ? QColor(90, 126, 160) : QColor(126, 126, 126);
    const QColor outlineColor = ic.isEmbedded() ? QColor(58, 82, 110) : QColor(78, 78, 78);

    // IC body: styled like a physical DIP package.
    painter->setBrush(bodyColor);
    painter->setPen(QPen(QBrush(outlineColor), 0.5, Qt::SolidLine));
    const QRectF finalRect = bounds.adjusted(kBodyInset, 0, -kBodyInset, 0);
    painter->drawRoundedRect(finalRect, 3, 3);

    // Centre the wiRedPanda mascot logo on the body, rendered as vectors at its native size.
    // The mascot is decoration, like the baked-in SVG pin text, so it stays upright.
    QSvgRenderer &logo = icLogoRenderer();
    const QSizeF logoSize = logo.defaultSize();
    const QRectF logoRect(finalRect.center() - QPointF(logoSize.width() / 2, logoSize.height() / 2), logoSize);
    painter->save();
    setUpright(ic, painter, logoRect.center());
    logo.render(painter, logoRect);
    painter->restore();

    // Thin dark strip at the bottom edge to simulate the package shadow/bevel.
    painter->setBrush(outlineColor);
    painter->setPen(QPen(QBrush(outlineColor), 0.5, Qt::SolidLine));
    QRectF shadowRect(finalRect.bottomLeft(), finalRect.bottomRight());
    shadowRect.adjust(0, -kShadowHeight, 0, 0);
    painter->drawRoundedRect(shadowRect, 3, 3);

    // Orientation notch (semicircle) at the top centre, matching the physical DIP pin-1 convention.
    // drawChord angle parameters are in 1/16th-degree units; -180*16 = lower half-circle.
    const QRectF topCenter(finalRect.topLeft() + QPointF(18, -12), QSizeF(24, 24));
    painter->drawChord(topCenter, 0, -180 * 16);

    painter->restore();
}

QRectF ICRenderer::loupeRect(const IC &ic)
{
    constexpr qreal size = 14;
    const QPointF bodyCorner = ic.boundingRect().bottomRight() - QPointF(kBodyInset, kShadowHeight);
    return {bodyCorner - QPointF(size + 4, size + 1), QSizeF(size, size)};
}

void ICRenderer::drawLoupe(const IC &ic, QPainter *painter)
{
    const QRectF rect = loupeRect(ic);
    const QColor inkColor(50, 50, 50);

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    setUpright(ic, painter, rect.center());

    // A light plate, so that the loupe stands out from both body colours
    painter->setPen(QPen(inkColor, 0.5));
    painter->setBrush(QColor(245, 245, 245));
    painter->drawRoundedRect(rect, 3, 3);

    painter->setPen(QPen(inkColor, 1.6, Qt::SolidLine, Qt::RoundCap));
    painter->setBrush(Qt::NoBrush);
    painter->drawEllipse(rect.topLeft() + QPointF(6, 6), 3.2, 3.2);
    painter->drawLine(rect.topLeft() + QPointF(8.5, 8.5), rect.topLeft() + QPointF(11.2, 11.2));

    painter->restore();
}

void ICRenderer::generatePreviewPixmap(IC &ic, const QList<QGraphicsItem *> &items)
{
    // Split the freshly-deserialized items into elements and connections.  The
    // boundary Input/Output elements are still in their designed form here; the
    // substitution to proxy Nodes happens later in processLoadedItems().
    QVector<GraphicElement *> elements;
    QVector<Connection *> connections;
    elements.reserve(items.size());
    connections.reserve(items.size());
    for (auto *item : items) {
        if (auto *conn = qgraphicsitem_cast<Connection *>(item)) {
            connections.append(conn);
        } else if (auto *elm = qgraphicsitem_cast<GraphicElement *>(item)) {
            elements.append(elm);
        }
    }

    // Skip for empty or very large circuits.
    if (elements.isEmpty() || elements.size() > ICPreviewPopup::MaxElementCount) {
        ic.m_previewPixmap = QPixmap();
        return;
    }

    // Temporarily borrow the items into a throwaway scene so QGraphicsScene::render()
    // can be used without disturbing the real scene.  The scope guard guarantees
    // cleanup even if render() throws.
    QGraphicsScene tempScene;
    tempScene.setBackgroundBrush(QColor(42, 42, 42));

    auto cleanup = qScopeGuard([&] {
        for (auto *elm  : std::as_const(elements))    { tempScene.removeItem(elm);  }
        for (auto *conn : std::as_const(connections)) { tempScene.removeItem(conn); }
    });

    for (auto *elm : std::as_const(elements)) {
        tempScene.addItem(elm);
    }
    for (auto *conn : std::as_const(connections)) {
        tempScene.addItem(conn);
    }

    // Compute the bounding rect with some padding
    const QRectF sourceRect = tempScene.itemsBoundingRect().adjusted(-16, -16, 16, 16);

    // Defense-in-depth: a non-finite item geometry makes the bounding rect NaN,
    // and QSizeF::toSize() asserts (!qIsNaN) on a NaN dimension → process abort.
    // The load-side guards reject non-finite element position/rotation up front;
    // skip the (non-essential) preview here for any other geometry source rather
    // than crash.  Surfaced by libFuzzer (fuzz_ic_file).
    if (!std::isfinite(sourceRect.width()) || !std::isfinite(sourceRect.height())) {
        ic.m_previewPixmap = QPixmap();
        return;
    }

    // Scale to fit within max preview dimensions while preserving aspect ratio
    QSize targetSize = sourceRect.size().toSize();
    targetSize.scale(ICPreviewPopup::MaxWidth, ICPreviewPopup::MaxHeight, Qt::KeepAspectRatio);

    if (targetSize.isEmpty()) {
        ic.m_previewPixmap = QPixmap();
        return;
    }

    // QPixmap(QSize) is uninitialised; tempScene.render() paints the background
    // brush over the source→target affine, but subpixel rounding can leave a
    // 1-pixel sliver unpainted at the right/bottom edge, exposing whatever was
    // in memory (commonly white on Windows).  Fill explicitly to avoid that.
    QPixmap preview(targetSize);
    preview.fill(QColor(42, 42, 42));

    QPainter painter(&preview);
    painter.setRenderHint(QPainter::Antialiasing);
    tempScene.render(&painter, QRectF(), sourceRect);
    painter.end();

    ic.m_previewPixmap = preview;
}
