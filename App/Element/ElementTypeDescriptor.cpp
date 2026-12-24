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

    if (!reg.contains(type)) {
        Q_ASSERT_X(false, "ElementTypeDescriptor::of", "the element type has no descriptor");
        qCWarning(zero) << "No descriptor for element type" << static_cast<int>(type);
        static const ElementTypeDescriptor none = [] {
            ElementTypeDescriptor descriptor;
            descriptor.pixmapPath = [] { return QString(); };
            return descriptor;
        }();
        return none;
    }

    return reg[type];
}

bool ElementTypeDescriptor::has(ElementType type)
{
    return registry().contains(type);
}

QStringList ElementTypeDescriptor::defaultAppearances() const
{
    QStringList pictures;
    pictures.reserve(appearanceSlots.size());
    for (const AppearanceSlot &slot : appearanceSlots) {
        pictures.append(slot.picture.isEmpty() ? pixmapPath() : slot.picture);
    }
    return pictures;
}

int ElementTypeDescriptor::appearanceSlot(const QString &key) const
{
    for (qsizetype index = 0; index < appearanceSlots.size(); ++index) {
        if (appearanceSlots.at(index).key == key) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

std::optional<QString> ElementTypeDescriptor::appearanceKeyAt(const qsizetype position) const
{
    if (!appearancePositions.isEmpty()) {
        return (position >= 0) && (position < appearancePositions.size()) ? std::optional(appearancePositions.at(position))
                                                                         : std::nullopt;
    }
    return (position >= 0) && (position < appearanceSlots.size()) ? std::optional(appearanceSlots.at(position).key)
                                                                 : std::nullopt;
}

qsizetype ElementTypeDescriptor::appearancePosition(const QString &key) const
{
    return appearancePositions.isEmpty() ? appearanceSlot(key) : appearancePositions.indexOf(key);
}
