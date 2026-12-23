// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/ElementMetadata.h"

#include "App/Core/Common.h"

QMap<ElementType, ElementMetadata> &ElementMetadataRegistry::registry()
{
    // QMap (not QHash): registrations happen via static-inline lambdas in each
    // element's .cpp translation unit before QApplication::exec() runs, and
    // iteration order over this registry is otherwise unspecified between
    // runs/platforms unless insertion order is preserved — some serialization
    // paths rely on that. Single-threaded at startup; concurrent access after
    // is undefined.
    static QMap<ElementType, ElementMetadata> s_registry;
    return s_registry;
}

void ElementMetadataRegistry::registerMetadata(const ElementMetadata &meta)
{
    registry()[meta.type] = meta;
}

const ElementMetadata &ElementMetadataRegistry::metadata(ElementType type)
{
    auto &reg = registry();

    if (!reg.contains(type)) {
        Q_ASSERT_X(false, "ElementMetadataRegistry::metadata", "no metadata is registered for the element type");
        qCWarning(zero) << "No metadata registered for element type" << static_cast<int>(type);
        static const ElementMetadata none = [] {
            ElementMetadata meta;
            meta.pixmapPath = [] { return QString(); };
            return meta;
        }();
        return none;
    }

    return reg[type];
}

bool ElementMetadataRegistry::hasMetadata(ElementType type)
{
    return registry().contains(type);
}
