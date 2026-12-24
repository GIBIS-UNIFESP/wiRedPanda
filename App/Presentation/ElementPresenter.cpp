// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Presentation/ElementPresenter.h"

#include <initializer_list>
#include <utility>

#include <QHash>
#include <QHashFunctions>
#include <QPointF>
#include <QSizeF>
#include <QString>

#include "App/Element/BodyPainter.h"
#include "App/Element/Element.h"
#include "App/Element/LabelMeasure.h"
#include "App/Presentation/ElementPainter.h"
#include "App/Presentation/ElementPictures.h"
#include "App/Presentation/FootprintPresenters.h"
#include "App/Presentation/LabelMetrics.h"
#include "App/Presentation/PicturePresenters.h"

namespace ElementPresenterDetail {

/// The model's BodyMeasure.
class PresenterBodyMeasure final : public BodyMeasure
{
public:
    BodyShape measure(const Element &element) const override
    {
        return ElementPresenter::of(element.elementType()).measure(element);
    }
};

/// The model's LabelMeasure: a label goes where its element's presenter puts it, and takes the room LabelMetrics finds.
class PresenterLabelMeasure final : public LabelMeasure
{
public:
    LabelShape measure(const Element &element) const override
    {
        const LabelPlacement place = ElementPresenter::of(element.elementType()).label(element);
        LabelShape shape{place.anchor, place.rotation, {}, element.labelShown()};
        // An element is measured at each of its changes, and few of them are of its text, whose layout costs the most
        const LabelShape &before = element.labelShape();
        shape.box = (shape.text == before.text) ? before.box : LabelMetrics::size(shape.text);
        return shape;
    }

    const QFont &font() const override { return LabelMetrics::font(); }
};

/// What installPresenters() registers.
QHash<ElementType, const ElementPresenter *> &registry()
{
    static QHash<ElementType, const ElementPresenter *> presenters;
    return presenters;
}

} // namespace ElementPresenterDetail

void AppearanceKey::setOrientation(const Element &element)
{
    rotation = ElementPictures::canonicalTurn(element.rotation());
    flipX = element.isFlippedX();
    flipY = element.isFlippedY();
}

size_t qHash(const AppearanceKey &key, const size_t seed)
{
    // A number that is -0 equals one that is 0, and Qt gives both one hash
    const qint64 picture = key.picture ? qint64(*key.picture) : qint64(-1);
    const auto &[left, top, width, height] = key.footprint;
    return qHashMulti(seed, qToUnderlying(key.type), picture, key.state, left, top, width, height, key.rotation,
                      key.flipX, key.flipY, key.text);
}

int ElementPresenter::pictureSlot(const Element &element) const
{
    Q_UNUSED(element)
    return 0;
}

LabelPlacement ElementPresenter::label(const Element &element) const
{
    Q_UNUSED(element)
    return {.anchor = {0, 64}};
}

std::optional<Operation> ElementPresenter::activationAt(const Element &element, const QPointF &point) const
{
    Q_UNUSED(point)
    return element.hasOperation(Operation::Press) ? std::optional<Operation>(Operation::Press) : std::nullopt;
}

void ElementPresenter::add(const ElementType type, const ElementPresenter *presenter)
{
    ElementPresenterDetail::registry().insert(type, presenter);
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
    static const NodePresenter node;
    // Each input's segment, as the slot of the display's default appearance list
    static const SegmentDisplayPresenter display7({7, 6, 5, 4, 1, 2, 8, 3});
    static const SegmentDisplayPresenter display14({7, 6, 5, 4, 1, 2, 15, 3, 8, 9, 10, 11, 12, 13, 14});
    static const SegmentDisplayPresenter display16({9, 8, 7, 5, 6, 1, 2, 3, 17, 4, 10, 11, 12, 13, 14, 15, 16});
    static const MuxPresenter mux;
    static const DemuxPresenter demux;
    static const TruthTablePresenter truthTable;
    static const ICPresenter ic;
    static const TextPresenter text;

    // One row for each type, those shown as their picture too, so that a new type needs a choice made here
    const std::initializer_list<std::pair<ElementType, const ElementPresenter *>> presenters = {
        {ElementType::And, &picture},
        {ElementType::AudioBox, &audio},
        {ElementType::Buzzer, &audio},
        {ElementType::Clock, &level},
        {ElementType::DFlipFlop, &picture},
        {ElementType::DLatch, &picture},
        {ElementType::Demux, &demux},
        {ElementType::Display14, &display14},
        {ElementType::Display16, &display16},
        {ElementType::Display7, &display7},
        {ElementType::IC, &ic},
        {ElementType::InputButton, &level},
        {ElementType::InputGnd, &picture},
        {ElementType::InputRotary, &rotary},
        {ElementType::InputSwitch, &level},
        {ElementType::InputVcc, &picture},
        {ElementType::JKFlipFlop, &picture},
        {ElementType::Led, &led},
        {ElementType::Line, &picture},
        {ElementType::Mux, &mux},
        {ElementType::Nand, &picture},
        {ElementType::Node, &node},
        {ElementType::Nor, &picture},
        {ElementType::Not, &picture},
        {ElementType::Or, &picture},
        {ElementType::SRFlipFlop, &picture},
        {ElementType::SRLatch, &picture},
        {ElementType::TFlipFlop, &picture},
        {ElementType::Text, &text},
        {ElementType::TruthTable, &truthTable},
        {ElementType::Xnor, &picture},
        {ElementType::Xor, &picture},
    };
    for (const auto &[type, presenter] : presenters) {
        ElementPresenter::add(type, presenter);
    }

    static const PresenterBodyMeasure measure;
    static const PresenterLabelMeasure labelMeasure;
    BodyMeasure::install(&measure);
    BodyPainter::install(&ElementPainter::inCurrentTheme());
    LabelMeasure::install(&labelMeasure);
    PictureLibrary::install(&ElementPictures::instance());
}
