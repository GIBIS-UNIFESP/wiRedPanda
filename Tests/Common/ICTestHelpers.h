// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QDataStream>
#include <QDir>
#include <QFile>
#include <QMap>
#include <QRectF>
#include <QString>
#include <QVariant>

#include "App/Element/ElementFactory.h"
#include "App/Element/IC.h"
#include "App/IO/Serialization.h"
#include "App/Scene/ICRegistry.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"

namespace ICTestHelpers {

inline QByteArray readFile(const QString &path)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        return {};
    }
    return f.readAll();
}

/// A minimal, valid .panda payload (header + empty-element metadata) -- enough for
/// IC::loadFile()/loadFromBlob() to accept as real IC file content.
inline QByteArray minimalPandaBytes()
{
    QMap<QString, QVariant> metadata;
    metadata["dolphinFileName"] = QString();
    metadata["sceneRect"] = QRectF();

    QByteArray payload;
    QDataStream payloadStream(&payload, QIODevice::WriteOnly);
    payloadStream.setVersion(QDataStream::Qt_5_12);
    payloadStream << metadata;

    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    Serialization::writePayload(stream, payload);
    return data;
}

/// Stores the raw .panda file bytes as a blob and loads the IC.
inline void embedIC(IC *ic, const QByteArray &pandaBytes, const QString &blobName,
                    const QString &contextDir, ICRegistry *reg)
{
    reg->setBlob(blobName, pandaBytes);
    ic->setBlobName(blobName);
    ic->loadFromBlob(pandaBytes, contextDir);
}

/// Writes inner.panda into \a dir, a circuit with a gate and an AudioBox that use picture.svg and sound.wav, written
/// there too, and outer.panda, a circuit with an IC on inner.panda. Returns outer.panda's path, or none on a failure.
inline QString writeCircuitsWithFilesInside(const QDir &dir)
{
    const QString picture = dir.filePath("picture.svg");
    QFile sound(dir.filePath("sound.wav"));
    if (!QFile::copy(":/Components/Output/Led/WhiteLed.svg", picture) || !sound.open(QIODevice::WriteOnly)
        || (sound.write("not a real sound") <= 0)) {
        return {};
    }
    sound.close();
    // The copy keeps the resource's read-only permissions, and Windows does not remove a read-only file
    QFile::setPermissions(picture, QFileDevice::ReadOwner | QFileDevice::WriteOwner);

    WorkSpace inner;
    auto *gate = ElementFactory::buildElement(ElementType::And);
    inner.scene()->addItem(gate);
    gate->setAppearance(false, picture);
    auto *box = ElementFactory::buildElement(ElementType::AudioBox);
    inner.scene()->addItem(box);
    box->setParam(ParamId::AudioFile, sound.fileName());
    inner.save(dir.filePath("inner.panda"));

    WorkSpace outer;
    auto *ic = new IC;
    outer.scene()->addItem(ic);
    ic->loadFile(dir.filePath("inner.panda"), dir.path());
    outer.save(dir.filePath("outer.panda"));
    return dir.filePath("outer.panda");
}

} // namespace ICTestHelpers
