// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/GraphicElements/InputGND.h"

#include "App/Element/ElementFactory.h"
#include "App/Element/ElementInfo.h"
#include "App/Wiring/Port.h"

template<>
struct ElementInfo<InputGnd> {
    static constexpr ElementConstraints constraints{
        .type = ElementType::InputGnd,
        .group = ElementGroup::StaticInput,
        .minOutputSize = 1,
        .maxOutputSize = 1,
        .canChangeAppearance = true,
        // Static inputs are not rotatable as a whole; instead their output port rotates
        // around the element centre so the wire attachment point tracks the correct position.
        .rotatesGraphic = false,
    };
    static_assert(validate(constraints));

    static ElementTypeDescriptor describe()
    {
        auto descriptor = descriptorFromConstraints(constraints);
        descriptor.kernel = KernelKind::Constant;
        descriptor.pixmapPath = []{ return QStringLiteral(":/Components/Input/0.svg"); };
        descriptor.titleText = QT_TRANSLATE_NOOP("InputGnd", "GROUND");
        descriptor.translatedName = QT_TRANSLATE_NOOP("InputGnd", "GND");
        descriptor.trContext = "InputGnd";
        // Seed appearance lists from the constructor-supplied pixmap path (see And.cpp for details).
        descriptor.defaultAppearances = QStringList({":/Components/Input/0.svg"});
        return descriptor;
    } // LCOV_EXCL_LINE — recurring pattern 1: compiler-generated cleanup for the returned ElementTypeDescriptor's QString/QStringList members, never reached after the return above.

    static inline const bool registered = []() {
        ElementTypeDescriptor::add(describe());
        ElementFactory::registerCreator(constraints.type, [] { return new InputGnd(); });
        return true;
    }();
};

InputGnd::InputGnd(QGraphicsItem *parent)
    : Element(ElementType::InputGnd, parent)
{
    // GND always outputs logic LOW; set the port default so both the visual
    // wire colour and the simulation output vector are correct from the start.
    outputs().constFirst()->setDefaultStatus(Status::Inactive);
}
