// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Core/TestAudioService.h"

#include <memory>

#include <QAudioOutput>
#include <QAudioSink>
#include <QDataStream>
#include <QFile>
#include <QHash>
#include <QMediaPlayer>
#include <QTemporaryDir>
#include <QTest>
#include <QUrl>

#include "App/Core/AudioService.h"
#include "App/Core/SimulationHost.h"
#include "App/Core/ToneGenerator.h"
#include "App/Element/AudioOutput.h"
#include "App/Element/ElementFactory.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/Simulation/Simulation.h"
#include "App/Wiring/Connection.h"
#include "App/Wiring/Port.h"
#include "Tests/Common/TestUtils.h"

namespace TestAudioServiceHelpers {

/// A switch wired to an audio element of type \a type in a workspace's scene, the simulation built.
struct Wired {
    Element *input = ElementFactory::buildElement(ElementType::InputSwitch);
    Element *audio;

    Wired(WorkSpace &workspace, const ElementType type)
        : audio(ElementFactory::buildElement(type))
    {
        CircuitBuilder builder(workspace.scene());
        builder.add(input, audio);
        builder.connect(input, 0, audio, 0);
        builder.initSimulation();
    }

    /// Sets the switch to \a on and runs a tick, whose visual push plays or stops the element.
    void set(WorkSpace &workspace, const bool on) const
    {
        input->setOn(on);
        workspace.scene()->simulation()->update();
    }
};

/// Returns what \a element's voice holds; an element without a voice plays nothing.
AudioService::Playback playback(const Element &element)
{
    return AudioService::instance().playback(element).value_or(AudioService::Playback{});
}

/// Writes the built-in sound, which the media backend can read, to \a path.
bool writeSound(const QString &path)
{
    return QFile::copy(QString::fromLatin1(AudioOutput::builtInSound), path);
}

/// A host that keeps what it hears of the push.
class ListeningHost : public SimulationHost
{
public:
    QList<QGraphicsItem *> simulationItems() const override { return items; }
    void setMuted(bool) override {}
    void playbackChanged(const QList<Element *> &elements) override { heard.append(elements); }

    QList<QGraphicsItem *> items;
    QList<QList<Element *>> heard;
};

} // namespace TestAudioServiceHelpers

using TestAudioServiceHelpers::playback;
using TestAudioServiceHelpers::Wired;

void TestAudioService::testThePushPlaysAndStopsABuzzer()
{
    // The visual push plays an audio element while its input is Active, and stops it otherwise
    WorkSpace workspace;
    const Wired wired(workspace, ElementType::Buzzer);

    wired.set(workspace, true);
    QVERIFY(wired.audio->param<bool>(ParamId::Playing));
    QVERIFY(playback(*wired.audio).sounding);

    wired.set(workspace, false);
    QVERIFY(!wired.audio->param<bool>(ParamId::Playing));
    QVERIFY(!playback(*wired.audio).sounding);

    wired.set(workspace, true);
    QVERIFY(playback(*wired.audio).sounding);
}

void TestAudioService::testThePushTellsTheHostWhatItStartedAndStopped()
{
    // The host hears of each audio element the push starts or stops, once, and of nothing else
    Element input{ElementType::InputSwitch};
    Element buzzer{ElementType::Buzzer};
    Element led{ElementType::Led};
    auto toBuzzer = std::make_unique<Connection>();
    toBuzzer->setStartPort(input.outputPort());
    toBuzzer->setEndPort(buzzer.inputPort(0));
    auto toLed = std::make_unique<Connection>();
    toLed->setStartPort(input.outputPort());
    toLed->setEndPort(led.inputPort(0));
    TestAudioServiceHelpers::ListeningHost host;
    host.items = {&input, &buzzer, &led, toBuzzer.get(), toLed.get()};
    Simulation simulation(&host);

    simulation.update();
    QVERIFY(host.heard.isEmpty());

    input.setOn(true);
    simulation.update();
    simulation.update();
    QCOMPARE(host.heard.size(), 1);
    QCOMPARE(host.heard.constFirst(), QList<Element *>{&buzzer});
    QVERIFY(buzzer.param<bool>(ParamId::Playing));

    input.setOn(false);
    simulation.update();
    QCOMPARE(host.heard.size(), 2);
    QCOMPARE(host.heard.constLast(), QList<Element *>{&buzzer});
    QVERIFY(!buzzer.param<bool>(ParamId::Playing));
}

void TestAudioService::testALoadLeavesAPlayingVoiceAsItIs()
{
    // A snapshot's restore, as an undo of a property runs, loads the element where it is: it plays on while its input
    // stays Active, and stops on the push that finds it Inactive
    WorkSpace workspace;
    const Wired wired(workspace, ElementType::Buzzer);
    wired.set(workspace, true);
    QVERIFY(playback(*wired.audio).sounding);

    QByteArray data;
    {
        QDataStream out(&data, QIODevice::WriteOnly);
        Serialization::writePandaHeader(out);
        wired.audio->save(out, {.purpose = SerializationPurpose::InMemorySnapshot});
    }
    QDataStream in(data);
    const QVersionNumber version = Serialization::readPandaHeader(in);
    QHash<quint64, Port *> portMap;
    auto context = workspace.scene()->deserializationContext(portMap, version, SerializationPurpose::InMemorySnapshot);
    wired.audio->load(in, context);
    QVERIFY(wired.audio->param<bool>(ParamId::Playing));
    QVERIFY(playback(*wired.audio).sounding);
    workspace.scene()->simulation()->update();
    QVERIFY(playback(*wired.audio).sounding);

    wired.set(workspace, false);
    QVERIFY(!playback(*wired.audio).sounding);
}

void TestAudioService::testAnAudioBoxPlaysItsFileOrTheBuiltInSound()
{
    // An audio box plays its file; one that cannot be read keeps its path while the built-in sound plays in its place,
    // until the box plays with the file back
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("sound.wav");
    QVERIFY(TestAudioServiceHelpers::writeSound(path));

    WorkSpace workspace;
    const Wired wired(workspace, ElementType::AudioBox);
    wired.audio->setParam(ParamId::AudioFile, path);
    wired.set(workspace, true);
    QCOMPARE(playback(*wired.audio).source, path);

    wired.set(workspace, false);
    // The copy of a resource is read-only, which Windows does not remove
    QVERIFY(QFile::setPermissions(path, QFile::ReadOwner | QFile::WriteOwner));
    QVERIFY(QFile::rename(path, dir.filePath("away.wav")));
    wired.set(workspace, true);
    QCOMPARE(wired.audio->param<QString>(ParamId::AudioFile), path);
    QCOMPARE(playback(*wired.audio).source, QString::fromLatin1(AudioOutput::builtInSound));

    wired.set(workspace, false);
    QVERIFY(QFile::rename(dir.filePath("away.wav"), path));
    wired.set(workspace, true);
    QCOMPARE(playback(*wired.audio).source, path);
}

void TestAudioService::testMuteIsPerDocument()
{
    // Each document has its own mute, which reaches every audio element of it, a buzzer and an audio box alike
    WorkSpace first;
    WorkSpace second;
    const Wired buzzer(first, ElementType::Buzzer);
    const Wired box(first, ElementType::AudioBox);
    const Wired other(second, ElementType::Buzzer);
    buzzer.set(first, true);
    box.set(first, true);
    other.set(second, true);

    first.scene()->mute(true);
    QVERIFY(AudioService::instance().isMuted(first.scene()));
    QVERIFY(!AudioService::instance().isMuted(second.scene()));
    QVERIFY(playback(*buzzer.audio).muted);
    QVERIFY(playback(*box.audio).muted);
    QVERIFY(!playback(*other.audio).muted);
    QVERIFY(playback(*buzzer.audio).sounding);

    first.scene()->mute(false);
    QVERIFY(!playback(*buzzer.audio).muted);
    QVERIFY(!playback(*box.audio).muted);
}

void TestAudioService::testAnElementAddedToAMutedDocumentStartsMuted()
{
    // An element that starts playing in a muted document, or comes into one playing, is muted from the start
    WorkSpace workspace;
    workspace.scene()->mute(true);
    const Wired wired(workspace, ElementType::Buzzer);
    wired.set(workspace, true);
    QVERIFY(playback(*wired.audio).sounding);
    QVERIFY(playback(*wired.audio).muted);

    auto *added = ElementFactory::buildElement(ElementType::Buzzer);
    added->setParam(ParamId::Playing, true);
    workspace.scene()->addItem(added);
    QVERIFY(playback(*added).sounding);
    QVERIFY(playback(*added).muted);
}

void TestAudioService::testAPauseMutesAndAResumeTakesTheUsersMute()
{
    // Pausing the simulation mutes its document; resuming takes the user's mute back
    WorkSpace workspace;
    const Wired wired(workspace, ElementType::Buzzer);
    auto *simulation = workspace.scene()->simulation();
    simulation->start();
    wired.set(workspace, true);
    QVERIFY(playback(*wired.audio).sounding);
    QVERIFY(!playback(*wired.audio).muted);

    simulation->stop();
    QVERIFY(playback(*wired.audio).muted);
    simulation->start();
    QVERIFY(!playback(*wired.audio).muted);

    simulation->setUserMuted(true);
    simulation->stop();
    simulation->start();
    QVERIFY(playback(*wired.audio).muted);
    simulation->stop();
}

void TestAudioService::testAParameterChangedReachesTheVoice()
{
    // A new volume, tone or sound file reaches the voice while it plays
    WorkSpace workspace;
    const Wired buzzer(workspace, ElementType::Buzzer);
    buzzer.set(workspace, true);
    buzzer.audio->setParam(ParamId::Volume, 0.2);
    buzzer.audio->setParam(ParamId::Frequency, 880.0);
    QCOMPARE(playback(*buzzer.audio).volume, 0.2);
    QCOMPARE(playback(*buzzer.audio).frequency, 880.0);
    QVERIFY(playback(*buzzer.audio).sounding);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("sound.wav");
    QVERIFY(TestAudioServiceHelpers::writeSound(path));
    const Wired box(workspace, ElementType::AudioBox);
    box.set(workspace, true);
    box.audio->setParam(ParamId::AudioFile, path);
    box.audio->setParam(ParamId::Volume, 0.7);
    QCOMPARE(playback(*box.audio).source, path);
    QCOMPARE(playback(*box.audio).volume, 0.7);
    QVERIFY(playback(*box.audio).sounding);
}

void TestAudioService::testAnElementRemovedStopsAndOneBackPlays()
{
    // An element that leaves its document plays nothing; one that comes back playing, as a deletion undone does, plays
    WorkSpace workspace;
    const Wired wired(workspace, ElementType::Buzzer);
    wired.set(workspace, true);

    workspace.scene()->removeItem(wired.audio);
    QVERIFY(!AudioService::instance().playback(*wired.audio));

    workspace.scene()->addItem(wired.audio);
    QVERIFY(playback(*wired.audio).sounding);
}

void TestAudioService::testADestroyedElementDropsItsVoice()
{
    // An element deleted while it plays takes its voice with it
    WorkSpace workspace;
    auto *buzzer = ElementFactory::buildElement(ElementType::Buzzer);
    buzzer->setParam(ParamId::Playing, true);
    workspace.scene()->addItem(buzzer);
    const Element *gone = buzzer;
    QVERIFY(AudioService::instance().m_voices.contains(gone));

    delete buzzer;
    QVERIFY(!AudioService::instance().m_voices.contains(gone));
}

void TestAudioService::testOnlyAnAudioElementThatPlayedGetsAVoice()
{
    // An audio element that never played has no voice, and no other element ever gets one
    WorkSpace workspace;
    const Wired wired(workspace, ElementType::Buzzer);
    wired.set(workspace, false);
    QVERIFY(!AudioService::instance().playback(*wired.audio));

    wired.audio->setParam(ParamId::Volume, 0.9);
    QVERIFY(!AudioService::instance().playback(*wired.audio));

    // An element with no ParamId::Playing is not asked for it, which a debug build asserts
    AudioService::instance().sync(*wired.input);
    QVERIFY(!AudioService::instance().playback(*wired.input));
}

void TestAudioService::testTheHardwareFollowsTheVoice()
{
    // With an output device, a buzzer's sink and generator and an audio box's player and output follow the voice
    if (!AudioService::instance().m_hasOutputDevice) {
        QSKIP("No audio output device");
    }

    WorkSpace workspace;
    const Wired buzzer(workspace, ElementType::Buzzer);
    buzzer.set(workspace, true);
    buzzer.audio->setParam(ParamId::Frequency, 880.0);
    buzzer.audio->setParam(ParamId::Volume, 0.2);
    const auto &tone = *AudioService::instance().m_voices.at(buzzer.audio);
    QCOMPARE(tone.generator->frequency(), 880.0);
    QVERIFY(tone.generator->isOpen());
    // The sink keeps a float
    QCOMPARE(static_cast<float>(tone.sink->volume()), 0.2F);
    workspace.scene()->mute(true);
    QCOMPARE(tone.sink->volume(), 0.0);
    workspace.scene()->mute(false);
    QCOMPARE(static_cast<float>(tone.sink->volume()), 0.2F);
    buzzer.set(workspace, false);
    QVERIFY(!tone.generator->isOpen());

    const Wired box(workspace, ElementType::AudioBox);
    box.set(workspace, true);
    box.audio->setParam(ParamId::Volume, 0.3);
    const auto &sound = *AudioService::instance().m_voices.at(box.audio);
    QCOMPARE(sound.output->volume(), 0.3F);
    QCOMPARE(sound.player->source(), QUrl("qrc" + QString::fromLatin1(AudioOutput::builtInSound)));
    workspace.scene()->mute(true);
    QVERIFY(sound.output->isMuted());
    workspace.scene()->mute(false);
    QVERIFY(!sound.output->isMuted());
}
