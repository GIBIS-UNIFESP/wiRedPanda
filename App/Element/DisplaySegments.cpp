// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/DisplaySegments.h"

#include <cstddef>

#include <QCoreApplication>
#include <QString>

#include "App/Element/Element.h"

namespace DisplaySegmentsDetail {

QString named(const DisplaySegment &segment, const QString &description)
{
    return QString("%1 (%2)").arg(QString::fromUtf8(segment.letter), description);
}

} // namespace DisplaySegmentsDetail

std::optional<PortAttributes> DisplaySegments::input(const Element &display,
                                                     const std::span<const DisplaySegment> segments,
                                                     const int index)
{
    const auto position = static_cast<std::size_t>(index);
    if ((index < 0) || (position >= segments.size())) {
        return std::nullopt;
    }

    const DisplaySegment segment = segments[position];
    const char *context = ElementTypeDescriptor::of(display.elementType()).trContext;
    PortAttributes attributes;
    attributes.derivedName = PortAttributes::DerivedName{
        .name = [segment, context] {
            return DisplaySegmentsDetail::named(segment, QCoreApplication::translate(context, segment.description));
        },
        .source = DisplaySegmentsDetail::named(segment, QString::fromUtf8(segment.description)),
    };
    attributes.position = QPointF(segment.x, segment.y);
    attributes.required = false;
    attributes.defaultStatus = Status::Inactive;
    return attributes;
}
