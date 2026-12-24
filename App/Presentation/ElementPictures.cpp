// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Presentation/ElementPictures.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include <QCache>
#include <QCoreApplication>
#include <QDateTime>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QPainter>
#include <QRegularExpression>
#include <QSvgRenderer>

#include "App/Core/ThemeManager.h"
#include "App/Element/Element.h"
#include "App/Element/ElementTypeDescriptor.h"
#include "App/Presentation/ElementPresenter.h"

namespace ElementPicturesDetail {

/// An opening tag of a picture's label: a `<text>`, or any element marked `class="pin-label"`, which is how a bundled
/// picture holds a pin's letter as an outline, needing no font. The name is this project's own, since drawing tools
/// give their groups plainer ones ("label"). Captures the tag's name.
const QRegularExpression &labelTag()
{
    static const QRegularExpression tag(QStringLiteral("<(text|[A-Za-z]+(?=[^>]*\\bclass\\s*=\\s*\"pin-label\"))\\b[^>]*>"));
    return tag;
}

/// Whether \a svgBytes holds a label to keep upright.
bool hasLabels(const QByteArray &svgBytes)
{
    return labelTag().match(QString::fromUtf8(svgBytes)).hasMatch();
}

/// Rewrites \a svgBytes so every label (see labelTag()) is counter-oriented about its own centre for the
/// element's current rotation \a angle and \a flipX / \a flipY. Pre-applying the inverse of the
/// item transform (Rotate(-angle) after the flip) means that after the element's own item-level
/// rotation + flip the glyphs end up upright and unmirrored, while still travelling to the
/// rotated/mirrored side. Transforming about each label's *own* centre composes cleanly with any
/// parent transform, so it is correct regardless of how the label is nested. Returns the input
/// unchanged on any parse failure.
QByteArray orientSvgLabels(const QByteArray &svgBytes, const qreal angle, const bool flipX, const bool flipY)
{
    static const QRegularExpression idAttr(QStringLiteral("\\bid\\s*=\\s*\"([^\"]*)\""));
    static const QRegularExpression transformAttr(QStringLiteral("\\btransform\\s*="));

    QString svg = QString::fromUtf8(svgBytes);

    // Pass 1: ensure every label's opening tag carries an id so boundsOnElement() can address it.
    // Inkscape already ids these, but be defensive for hand-written assets.
    {
        QString out;
        qsizetype last = 0;
        int generated = 0;
        auto matches = labelTag().globalMatch(svg);
        while (matches.hasNext()) {
            const auto match = matches.next();
            out += svg.mid(last, match.capturedStart() - last);
            QString tag = match.captured(0);
            if (!idAttr.match(tag).hasMatch()) {
                // Insert after the tag's name so the new attribute precedes the existing ones.
                tag.insert(match.capturedLength(1) + 1, QStringLiteral(" id=\"wpflip-text-%1\"").arg(generated++));
            }
            out += tag;
            last = match.capturedEnd();
        }
        out += svg.mid(last);
        svg = out;
    }

    QSvgRenderer probe(svg.toUtf8());
    if (!probe.isValid()) {
        return svgBytes;
    }

    const qreal sx = flipX ? -1.0 : 1.0;
    const qreal sy = flipY ? -1.0 : 1.0;

    // Pass 2: inject a counter-orientation transform on each label, pivoting about that label's
    // own centre. The item applies Flip ∘ Rotate(angle) to the pixmap content, so the inverse the
    // glyph must carry is Rotate(-angle) ∘ Flip (rotate outer, scale inner). The rotate term is
    // omitted at angle 0 and the scale term when unflipped, so the flip-only output is unchanged.
    QString out;
    qsizetype last = 0;
    auto matches = labelTag().globalMatch(svg);
    while (matches.hasNext()) {
        const auto match = matches.next();
        out += svg.mid(last, match.capturedStart() - last);
        QString tag = match.captured(0);

        const auto idMatch = idAttr.match(tag);
        if (idMatch.hasMatch() && !transformAttr.match(tag).hasMatch()) {
            const QRectF bounds = probe.boundsOnElement(idMatch.captured(1));
            if (!bounds.isEmpty()) {
                const QPointF c = bounds.center();
                QString ops;
                if (angle != 0.0) {
                    ops += QStringLiteral("rotate(%1) ").arg(-angle);
                }
                if (flipX || flipY) {
                    ops += QStringLiteral("scale(%1,%2) ").arg(sx).arg(sy);
                }
                const QString transform =
                    QStringLiteral(" transform=\"translate(%1,%2) %3translate(%4,%5)\"")
                        .arg(c.x()).arg(c.y()).arg(ops).arg(-c.x()).arg(-c.y());
                tag.insert(match.capturedLength(1) + 1, transform);
            }
        }

        out += tag;
        last = match.capturedEnd();
    }
    out += svg.mid(last);

    return out.toUtf8();
}

/// How a picture's labels are turned. By default, not at all.
struct Orientation {
    qreal angle = 0;
    bool flipX = false;
    bool flipY = false;

    friend bool operator==(const Orientation &, const Orientation &) = default;
};

/// What tells a variant from the others.
struct VariantKey {
    PictureId picture;
    Orientation orientation;

    friend bool operator==(const VariantKey &, const VariantKey &) = default;
};

size_t qHash(const VariantKey &key, const size_t seed = 0)
{
    const auto &[angle, flipX, flipY] = key.orientation;
    return qHashMulti(seed, qToUnderlying(key.picture), angle, flipX, flipY);
}

/// A picture as it was loaded.
struct Picture {
    QString path;
    QPixmap pixmap;
    QByteArray svg;        ///< The source, if its name says it is an SVG.
    bool labelled = false; ///< Whether there are labels in that.
    std::optional<PictureId> dark; ///< The one to show in the Dark theme, once shown in it: a sibling, or itself.
};

/// Every picture loaded, and the variants shown lately.
struct Library {
    std::vector<Picture> pictures;      ///< By id. None is ever dropped: elements hold the ids.
    QHash<QString, PictureId> versions; ///< The id of each file, by its path, time and size.
    QCache<VariantKey, PictureVariant> variants{ElementPictures::variantBudget};

    const Picture &picture(const PictureId id) const { return pictures.at(static_cast<size_t>(id)); }
};

Library &library()
{
    static Library library;
    return library;
}

/// The orientation the labels of \a element's picture have to make up for. An element that keeps its picture upright,
/// and moves only its ports, has none.
Orientation orientationOf(const Element &element)
{
    if (!element.rotatesGraphic()) {
        return {};
    }
    // MCP can ask for any angle, and turning left gives negative ones
    return {.angle = ElementPictures::canonicalTurn(element.rotation()), .flipX = element.isFlippedX(), .flipY = element.isFlippedY()};
}

/// Makes the variant of \a picture for \a orientation, whose labels are turned if it is not the default one.
PictureVariant makeVariant(const Picture &picture, const Orientation &orientation)
{
    PictureVariant variant{.pixmap = picture.pixmap, .renderer = nullptr};
    if (picture.svg.isEmpty()) {
        return variant;
    }
    const auto &[angle, flipX, flipY] = orientation;
    const bool turned = (orientation != Orientation());
    auto renderer = std::make_shared<QSvgRenderer>(turned ? orientSvgLabels(picture.svg, angle, flipX, flipY)
                                                          : picture.svg);
    if (!renderer->isValid()) {
        // No SVG after all, or one Qt cannot parse: its pixels are drawn, which the element's transform turns whole
        return variant;
    }
    if (turned) {
        variant.pixmap = QPixmap(renderer->defaultSize());
        variant.pixmap.fill(Qt::transparent);
        QPainter painter(&variant.pixmap);
        painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform | QPainter::TextAntialiasing);
        renderer->render(&painter);
        variant.oriented = true;
    }
    variant.renderer = std::move(renderer);
    return variant;
}

/// The picture to show for \a id in \a theme.
PictureId inTheme(const PictureId id, const Theme theme)
{
    if (theme != Theme::Dark) {
        return id;
    }
    const auto index = static_cast<size_t>(id);
    if (!library().pictures.at(index).dark) {
        const QString path = library().pictures.at(index).path;
        const QString darkPath = ElementPictures::themed(path, theme);
        // Loading it can move the pictures in memory, so this one is looked up again
        const PictureId dark = (darkPath != path) ? ElementPictures::instance().load(darkPath).value_or(id) : id;
        library().pictures.at(index).dark = dark;
    }
    return *library().pictures.at(index).dark;
}

/// The bytes \a variant takes besides those of \a picture: its own pixels, if it has any, and what its renderer made of
/// the source, which came to 2.67 bytes for each of its own, over the bundled pictures (Qt 6.12).
qsizetype bytesOf(const PictureVariant &variant, const Picture &picture)
{
    const QPixmap &pixmap = variant.pixmap;
    const qsizetype pixels = variant.oriented ? qsizetype(pixmap.width()) * pixmap.height() * pixmap.depth() / 8 : 0;
    return pixels + (variant.renderer ? picture.svg.size() * 8 / 3 : 0);
}

/// The variant of the picture \a id for \a orientation, made if there is none.
const PictureVariant *variantFor(const PictureId id, const Orientation &orientation)
{
    const Picture &picture = library().picture(id);
    // Without labels it is the same in every orientation: the element's transform turns it whole
    const VariantKey key{.picture = id, .orientation = picture.labelled ? orientation : Orientation()};
    auto &variants = library().variants;
    if (const PictureVariant *kept = variants.object(key)) {
        return kept;
    }
    // The cache makes room by dropping those asked for least recently. It would not keep one larger than all of it,
    // which has to be drawn too: that one takes the whole budget
    auto *made = new PictureVariant(makeVariant(picture, key.orientation));
    variants.insert(key, made, std::min(bytesOf(*made, picture), ElementPictures::variantBudget));
    return made;
}

} // namespace ElementPicturesDetail

const ElementPictures &ElementPictures::instance()
{
    static const ElementPictures pictures;
    return pictures;
}

std::optional<PictureId> ElementPictures::load(const QString &path) const
{
    using namespace ElementPicturesDetail;

    // A file saved again is another version, with an id of its own. A resource is what the program was built with
    QString version = path;
    if (!path.startsWith(QLatin1String(":/"))) {
        const QFileInfo info(path);
        version = QString("%1|%2|%3").arg(info.lastModified().toMSecsSinceEpoch()).arg(info.size()).arg(path);
    }
    auto &[pictures, versions, variants] = library();
    if (const auto known = versions.constFind(version); known != versions.constEnd()) {
        return *known;
    }

    Picture picture;
    picture.path = path;
    if (!picture.pixmap.load(path)) {
        return std::nullopt;
    }
    if (path.endsWith(".svg", Qt::CaseInsensitive)) {
        if (QFile file(path); file.open(QIODevice::ReadOnly)) {
            picture.svg = file.readAll();
        }
        picture.labelled = hasLabels(picture.svg);
    }

    if (pictures.empty()) {
        // A pixmap cannot outlive the application
        qAddPostRoutine([] {
            library().variants.clear();
            library().versions.clear();
            library().pictures.clear();
        });
    }
    const auto id = static_cast<PictureId>(pictures.size());
    pictures.push_back(std::move(picture));
    versions.insert(version, id);
    return id;
}

const PictureVariant *ElementPictures::shown(const Element &element, const Theme theme) const
{
    using namespace ElementPicturesDetail;
    const int slot = ElementPresenter::of(element.elementType()).pictureSlot(element);
    const std::optional<PictureId> id = element.appearance().picture(slot);
    return id ? variantFor(inTheme(*id, theme), orientationOf(element)) : nullptr;
}

std::optional<ShownPicture> ElementPictures::shownPicture(const Element &element) const
{
    const int slot = ElementPresenter::of(element.elementType()).pictureSlot(element);
    const std::optional<PictureId> id = element.appearance().picture(slot);
    if (!id) {
        return std::nullopt;
    }
    const bool turned = (ElementPicturesDetail::orientationOf(element) != ElementPicturesDetail::Orientation());
    return ShownPicture{.id = *id, .oriented = turned && isLabelled(*id)};
}

void ElementPictures::draw(QPainter &painter, const PictureVariant &variant)
{
    if (!variant.renderer) {
        painter.drawPixmap(0, 0, variant.pixmap);
        return;
    }
    // From the vectors, which the item's cache draws again at each zoom level
    painter.save();
    painter.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing | QPainter::SmoothPixmapTransform);
    variant.renderer->render(&painter, QRectF(QPointF(0, 0), variant.renderer->defaultSize()));
    painter.restore();
}

QPixmap ElementPictures::preview(const QString &path, const Theme theme, const QSize &size)
{
    const QPixmap picture(themed(path, theme));
    return picture.isNull() ? picture : picture.scaled(size, Qt::KeepAspectRatio, Qt::SmoothTransformation);
}

qreal ElementPictures::canonicalTurn(const qreal degrees)
{
    const qreal turn = std::fmod(degrees, 360);
    // Adding a whole turn to a tiny negative one rounds to 360, which is no turn
    return (turn < 0) ? std::fmod(turn + 360, 360) : turn;
}

bool ElementPictures::isLabelled(const PictureId id)
{
    return ElementPicturesDetail::library().picture(id).labelled;
}

qsizetype ElementPictures::variantCount(const PictureId id)
{
    const auto keys = ElementPicturesDetail::library().variants.keys();
    return std::count_if(keys.cbegin(), keys.cend(), [id](const auto &key) { return key.picture == id; });
}

qsizetype ElementPictures::variantBytes()
{
    return ElementPicturesDetail::library().variants.totalCost();
}

qsizetype ElementPictures::variantBytes(const PictureId id)
{
    const auto &[pictures, versions, variants] = ElementPicturesDetail::library();
    qsizetype bytes = 0;
    const auto keys = variants.keys();
    for (const auto &key : keys) {
        // Never null, the key being the cache's own; tested since GCC warns of a null dereference in a 32-bit build
        if (const PictureVariant *variant = (key.picture == id) ? variants.object(key) : nullptr) {
            bytes += ElementPicturesDetail::bytesOf(*variant, pictures.at(static_cast<size_t>(id)));
        }
    }
    return bytes;
}

QString ElementPictures::themed(const QString &path, const Theme theme)
{
    constexpr QLatin1String light("/Light/");
    const qsizetype folder = path.startsWith(QLatin1String(":/")) ? path.indexOf(light) : -1;
    if ((theme != Theme::Dark) || (folder < 0)) {
        return path;
    }
    const QString sibling = path.first(folder) + QLatin1String("/Dark/") + path.sliced(folder + light.size());
    return QFileInfo::exists(sibling) ? sibling : path;
}

QPixmap ElementPictures::typePicture(const ElementType type)
{
    // No type is described for the elements of an unknown one
    const QString path = (type != ElementType::Unknown) ? ElementTypeDescriptor::of(type).pixmapPath : QString();
    return path.isEmpty() ? QPixmap() : QPixmap(themed(path, ThemeManager::attributes().theme()));
}
