// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QDataStream>
#include <QImage>
#include <QKeySequence>
#include <QList>
#include <QPointF>
#include <QTest>

#include "App/Element/Element.h"
#include "App/IO/SerializationContext.h"
#include "App/Presentation/ElementPresenter.h"
#include "App/Simulation/Simulation.h"
#include "App/Versions.h"
#include "App/Wiring/Connection.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/Goldens.h"
#include "Tests/Common/TestUtils.h"

// Shared test implementations for the audio box and the buzzer.
namespace AudioElementTestHelpers {

/// Hand-builds a pre-2.4 (audio-not-yet-invented) old-format element stream and loads it into
/// \a element, exercising the "!hasAudio(version)" early return that no real fixture can reach:
/// audio elements (AudioBox/Buzzer) were only introduced at V_2_4, so no genuine .panda file
/// predating that version can ever contain one to load from -- this is the only way to reach
/// that guard clause at all. Layout mirrors ElementSerializer::loadOldFormat() exactly,
/// with 0 ports/appearances to sidestep needing valid port-name/appearance-index bookkeeping.
/// The caller is left to assert its own type-specific post-condition (audio()/frequency()
/// staying at whatever it was before, since load() must return before touching it).
inline void testLoadBeforeAudioExisted(Element &element)
{
    QByteArray data;
    QDataStream writeStream(&data, QIODevice::WriteOnly);
    writeStream << QPointF(10.0, 20.0);   // loadPos
    writeStream << 0.0;                   // loadRotation (qreal)
    writeStream << QString("old label");  // loadLabel (hasLabels since V_1_2)
    writeStream << quint64(1) << quint64(1) << quint64(1) << quint64(1); // loadPortsSize (V_1_3)
    writeStream << QKeySequence();        // loadTrigger (V_1_9)
    writeStream << quint64(0);            // loadInputPorts: inputSize = 0
    writeStream << quint64(0);            // loadOutputPorts: outputSize = 0
    // hasAppearanceNames() is V_2_7 -- false below V_2_4, so nothing further is written.

    QHash<quint64, Port *> portMap;
    SerializationContext context = {portMap, Versions::V_1_9, SerializationPurpose::PortableFile};

    QDataStream readStream(data);
    element.load(readStream, context);

    QCOMPARE(readStream.status(), QDataStream::Ok);
}

/// An audio output of \a type plays on Active only, and its picture shows Unknown and Error each apart from 0, from 1
/// and from each other, by a mark, as an LED's (plan 5, §2.16). Its input, which is required, reads Error unconnected.
inline void testPlaysOnActiveOnlyAndMarksUnknownAndError(const ElementType type)
{
    Element source{ElementType::InputSwitch};
    Element audio{type};
    audio.refresh();
    QCOMPARE(audio.inputPort()->status(), Status::Error);
    QCOMPARE(static_cast<Status>(audio.param<int>(ParamId::Mark)), Status::Error);

    Connection wire;
    wire.setStartPort(source.outputPort());
    wire.setEndPort(audio.inputPort());
    const QList<Status> values{Status::Inactive, Status::Active, Status::Unknown, Status::Error};
    const ElementPresenter &presenter = ElementPresenter::of(type);
    for (const Theme theme : {Theme::Light, Theme::Dark}) {
        QList<QImage> drawn;
        QList<AppearanceKey> keys;
        for (const Status value : values) {
            audio.inputPort()->setStatus(value);
            audio.refresh();
            Simulation::updatePlaying(&audio);
            const bool marked = (value == Status::Unknown) || (value == Status::Error);
            QCOMPARE(audio.param<bool>(ParamId::Playing), value == Status::Active);
            QCOMPARE(static_cast<Status>(audio.param<int>(ParamId::Mark)), marked ? value : Status::Inactive);
            drawn.append(TestUtils::drawBody(audio, theme, true));
            keys.append(presenter.appearanceKey(audio));
        }
        // Each of the four draws otherwise than the others in gray levels, where a hue alone tells none apart, and has
        // a key of its own
        for (int i = 0; i < values.size(); ++i) {
            for (int j = i + 1; j < values.size(); ++j) {
                const QString pair = QString("%1 and %2, theme %3")
                                         .arg(TestUtils::snapshotStatus(values.at(i)), TestUtils::snapshotStatus(values.at(j)))
                                         .arg(static_cast<int>(theme));
                QVERIFY2(drawn.at(i) != drawn.at(j), qPrintable(pair + " draw alike"));
                QVERIFY2(!(keys.at(i) == keys.at(j)), qPrintable(pair + " have one key"));
            }
        }
    }
}
} // namespace AudioElementTestHelpers
