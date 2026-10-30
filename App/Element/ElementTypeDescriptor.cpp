// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/ElementTypeDescriptor.h"

#include "App/Core/Common.h"

QMap<ElementType, ElementTypeDescriptor> &ElementTypeDescriptor::registry()
{
    // QMap (not QHash): a node-based map, so the descriptor references elements hold
    // (Element::m_descriptor) stay valid as types are added. Registered single-threaded
    // at start-up; concurrent access after that is undefined.
    static QMap<ElementType, ElementTypeDescriptor> s_registry;
    return s_registry;
}

void ElementTypeDescriptor::add(const ElementTypeDescriptor &descriptor)
{
    registry()[descriptor.type] = descriptor;
}

const ElementTypeDescriptor &ElementTypeDescriptor::of(ElementType type)
{
    auto &reg = registry();

    // Every type the interface and the factory name has a descriptor; a stream's type is checked before it gets here
    if (!reg.contains(type)) {
        Q_ASSERT_X(false, "ElementTypeDescriptor::of", "no descriptor added for this element type");
        qCWarning(zero) << "No descriptor added for element type" << static_cast<int>(type);
        static const ElementTypeDescriptor none;
        return none;
    }

    return reg[type];
}

bool ElementTypeDescriptor::has(ElementType type)
{
    return registry().contains(type);
}
