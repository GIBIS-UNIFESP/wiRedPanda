// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Presentation/ElementPresenter.h"

#include <initializer_list>
#include <utility>

#include <QHash>
#include <QPainter>
#include <QPen>
#include <QRectF>
#include <QTransform>

#include "App/Core/ThemeManager.h"
#include "App/Element/BodyPainter.h"
#include "App/Element/Element.h"
#include "App/Element/ElementAppearance.h"
#include "App/Element/GraphicElements/InputRotary.h"
#include "App/Presentation/ElementPictures.h"

namespace ElementPresenterDetail {

/// The space of the picture \a element shows, whose corner is the element's origin; empty while it shows none.
QRectF pictureRect(const Element &element)
{
    const PictureVariant *picture = ElementPictures::instance().shown(element);
    return picture ? QRectF(picture->pixmap.rect()) : QRectF();
}

/// The presenter of most types, whose body is the picture. An element draws what it has over it: a display its segments,
/// a rotary switch its marks.
class PicturePresenter : public ElementPresenter
{
public:
    BodyShape measure(const Element &element) const override
    {
        const QRectF picture = pictureRect(element);
        return {.body = picture, .centre = picture.center()};
    }

    void paintBody(QPainter &painter, const Element &element, const BodyContext &) const override
    {
        if (const PictureVariant *picture = ElementPictures::instance().shown(element)) {
            ElementPictures::draw(painter, *picture);
        }
        element.drawBody(painter);
    }
};

/// Shows an input's level: the first slot's picture while it is off, the second's while it is on.
class LevelPresenter : public PicturePresenter
{
public:
    int pictureSlot(const Element &element) const override { return element.param<bool>(ParamId::On) ? 1 : 0; }
};

/// Shows whether an audio output plays: the first slot's picture in silence, the second's as it plays.
class AudioPresenter : public PicturePresenter
{
public:
    int pictureSlot(const Element &element) const override { return element.param<bool>(ParamId::Playing) ? 1 : 0; }
};

/// Shows an LED's light: the slot is a parameter, since the LED works it out only as it reads its inputs.
class LedPresenter : public PicturePresenter
{
public:
    int pictureSlot(const Element &element) const override { return element.param<int>(ParamId::Lit); }
};

/// The presenter of the segment displays. Their segments are drawn in the 64x64 of the built-in picture, and past the
/// edges of a custom one that is smaller.
class SegmentDisplayPresenter : public PicturePresenter
{
public:
    BodyShape measure(const Element &element) const override
    {
        BodyShape shape = PicturePresenter::measure(element);
        shape.body |= QRectF(0, 0, 64, 64);
        return shape;
    }
};

/// The presenter of the rotary switch. A mark for each position, and the arrow at one of them, go around the picture's
/// centre at a distance that is right for the built-in dial and takes them out of a small custom picture.
class RotaryPresenter : public PicturePresenter
{
public:
    BodyShape measure(const Element &element) const override
    {
        BodyShape shape = PicturePresenter::measure(element);
        const int positions = element.outputSize();
        for (int position = 0; position < positions; ++position) {
            const auto turn = QTransform::fromTranslate(shape.centre.x(), shape.centre.y())
                                  .rotate(360.0 * position / positions)
                                  .translate(-shape.centre.x(), -shape.centre.y());
            shape.body |= turn.mapRect(InputRotary::paintedRect());
        }
        return shape;
    }
};

/// The presenter of the packages drawn as vectors to fit their ports: IC, Mux, Demux and TruthTable.
class FootprintPresenter : public ElementPresenter
{
public:
    BodyShape measure(const Element &element) const override
    {
        // An IC with no circuit yet has drawn no package: it still turns about the picture it has in the meantime
        const QRectF footprint = element.renderBodyBounds();
        const QRectF turned = element.appearance().hasRenderPixmap() ? footprint : pictureRect(element);
        return {.body = footprint, .centre = turned.center()};
    }

    void paintBody(QPainter &painter, const Element &element, const BodyContext &) const override
    {
        element.drawBody(painter);
    }
};

/// The presenter of Text, whose label and hint are items of its own below its picture: a click on them is on the text.
class TextPresenter : public PicturePresenter
{
public:
    BodyShape measure(const Element &element) const override
    {
        BodyShape shape = PicturePresenter::measure(element);
        shape.body |= element.childrenBoundingRect();
        return shape;
    }
};

/// The model's BodyMeasure.
class PresenterBodyMeasure final : public BodyMeasure
{
public:
    BodyShape measure(const Element &element) const override
    {
        return ElementPresenter::of(element.elementType()).measure(element);
    }
};

/// The model's BodyPainter: the selection, which looks the same whatever the type, and the body over it.
class PresenterBodyPainter final : public BodyPainter
{
public:
    void paint(QPainter &painter, const Element &element) const override
    {
        const ThemeAttributes &theme = ThemeManager::attributes();
        if (element.isSelected()) {
            paintSelection(painter, element.boundingRect(), theme);
        }
        ElementPresenter::of(element.elementType()).paintBody(painter, element, BodyContext{theme});
    }

private:
    static void paintSelection(QPainter &painter, const QRectF &around, const ThemeAttributes &theme)
    {
        // A thin line, and corners about as round as those of the bodies
        painter.save();
        painter.setPen(QPen(theme.m_selectionPen, 0.5));
        painter.setBrush(theme.m_selectionBrush);
        painter.drawRoundedRect(around, 5, 5);
        painter.restore();
    }
};

/// What installPresenters() registers.
QHash<ElementType, const ElementPresenter *> &registry()
{
    static QHash<ElementType, const ElementPresenter *> presenters;
    return presenters;
}

} // namespace ElementPresenterDetail

int ElementPresenter::pictureSlot(const Element &element) const
{
    Q_UNUSED(element)
    return 0;
}

const ElementPresenter *ElementPresenter::find(const ElementType type)
{
    return ElementPresenterDetail::registry().value(type);
}

const ElementPresenter &ElementPresenter::of(const ElementType type)
{
    if (const ElementPresenter *registered = find(type)) {
        return *registered;
    }
    // LCOV_EXCL_START -- TestElementPresenters finds a type that installPresenters() leaves out
    Q_ASSERT_X(false, "ElementPresenter::of()", "installPresenters() registers nothing for this type");
    static const ElementPresenterDetail::PicturePresenter plain;
    return plain;
    // LCOV_EXCL_STOP
}

void installPresenters()
{
    using namespace ElementPresenterDetail;
    static const PicturePresenter picture;
    static const LevelPresenter level;
    static const AudioPresenter audio;
    static const LedPresenter led;
    static const SegmentDisplayPresenter segmentDisplay;
    static const RotaryPresenter rotary;
    static const FootprintPresenter footprint;
    static const TextPresenter text;

    // One row for each type, those shown as their picture too, so that a new type needs a choice made here
    const std::initializer_list<std::pair<ElementType, const ElementPresenter *>> presenters = {
        {ElementType::And, &picture},
        {ElementType::AudioBox, &audio},
        {ElementType::Buzzer, &audio},
        {ElementType::Clock, &level},
        {ElementType::DFlipFlop, &picture},
        {ElementType::DLatch, &picture},
        {ElementType::Demux, &footprint},
        {ElementType::Display14, &segmentDisplay},
        {ElementType::Display16, &segmentDisplay},
        {ElementType::Display7, &segmentDisplay},
        {ElementType::IC, &footprint},
        {ElementType::InputButton, &level},
        {ElementType::InputGnd, &picture},
        {ElementType::InputRotary, &rotary},
        {ElementType::InputSwitch, &level},
        {ElementType::InputVcc, &picture},
        {ElementType::JKFlipFlop, &picture},
        {ElementType::Led, &led},
        {ElementType::Line, &picture},
        {ElementType::Mux, &footprint},
        {ElementType::Nand, &picture},
        {ElementType::Node, &picture},
        {ElementType::Nor, &picture},
        {ElementType::Not, &picture},
        {ElementType::Or, &picture},
        {ElementType::SRFlipFlop, &picture},
        {ElementType::SRLatch, &picture},
        {ElementType::TFlipFlop, &picture},
        {ElementType::Text, &text},
        {ElementType::TruthTable, &footprint},
        {ElementType::Xnor, &picture},
        {ElementType::Xor, &picture},
    };
    for (const auto &[type, presenter] : presenters) {
        registry().insert(type, presenter);
    }

    static const PresenterBodyMeasure measure;
    static const PresenterBodyPainter painter;
    BodyMeasure::install(&measure);
    BodyPainter::install(&painter);
    PictureLibrary::install(&ElementPictures::instance());
}
