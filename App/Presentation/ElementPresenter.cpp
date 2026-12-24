// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Presentation/ElementPresenter.h"

#include <initializer_list>
#include <utility>

#include <QHash>
#include <QPainter>
#include <QPen>
#include <QRectF>

#include "App/Core/ThemeManager.h"
#include "App/Element/BodyPainter.h"
#include "App/Element/Element.h"
#include "App/Element/ElementAppearance.h"
#include "App/Presentation/ElementPictures.h"
#include "App/Presentation/PicturePresenters.h"

namespace ElementPresenterDetail {

/// The presenter of the packages drawn as vectors to fit their ports: IC, Mux, Demux and TruthTable.
class FootprintPresenter : public ElementPresenter
{
public:
    BodyShape measure(const Element &element) const override
    {
        // An IC with no circuit yet has drawn no package: it still turns about the picture it has in the meantime
        const QRectF footprint = element.renderBodyBounds();
        const bool drawn = element.appearance().hasRenderPixmap();
        const QRectF turned = drawn ? footprint : PicturePresenter::pictureRect(element);
        return {.body = footprint, .centre = turned.center()};
    }

    void paintBody(QPainter &painter, const Element &element, const BodyContext &) const override
    {
        element.drawBody(painter);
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
    static const PicturePresenter plain;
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
    static const RotaryPresenter rotary;
    // Each input's segment, as the slot of the display's default appearance list
    static const SegmentDisplayPresenter display7({7, 6, 5, 4, 1, 2, 8, 3});
    static const SegmentDisplayPresenter display14({7, 6, 5, 4, 1, 2, 15, 3, 8, 9, 10, 11, 12, 13, 14});
    static const SegmentDisplayPresenter display16({9, 8, 7, 5, 6, 1, 2, 3, 17, 4, 10, 11, 12, 13, 14, 15, 16});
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
        {ElementType::Display14, &display14},
        {ElementType::Display16, &display16},
        {ElementType::Display7, &display7},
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
