// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Core/DragDropPayload.h"

#include <QDataStream>
#include <QMimeData>

#include "App/Core/Common.h"
#include "App/Core/MimeTypes.h"
#include "App/Element/ElementFactory.h"
#include "App/IO/Serialization.h"

DragDropPayload readDragDropPayload(QDataStream &stream)
{
    DragDropPayload payload;
    stream >> payload.offset;
    stream >> payload.type;
    payload.icFileName = Serialization::readBoundedString(stream);
    if (!stream.atEnd()) { stream >> payload.isEmbedded; }
    if (!stream.atEnd()) { payload.blobName = Serialization::readBoundedString(stream); }
    return payload;
}

std::optional<DragDropPayload> readDragDropPayload(const QMimeData *mimeData)
{
    const bool current = mimeData->hasFormat(MimeType::DragDrop);
    if (!current && !mimeData->hasFormat(MimeType::DragDropLegacy)) {
        return std::nullopt;
    }

    QByteArray itemData = mimeData->data(current ? MimeType::DragDrop : MimeType::DragDropLegacy);
    QDataStream stream(&itemData, QIODevice::ReadOnly);
    try {
        Serialization::readPandaHeader(stream);
        auto payload = readDragDropPayload(stream);
        if ((stream.status() != QDataStream::Ok) || !ElementFactory::hasCreator(payload.type)) {
            return std::nullopt;
        }
        return payload;
    } catch (const Pandaception &) {
        return std::nullopt;
    }
}
