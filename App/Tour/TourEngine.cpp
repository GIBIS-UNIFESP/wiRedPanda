// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Tour/TourEngine.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>

#include "App/Core/ExerciseTourResources.h"
#include "App/Core/InstallRelativePaths.h"
#include "App/Core/Settings.h"

namespace {

void fillTourStepFields(const QString &id, const QJsonObject &stepObj, TourStep &step)
{
    const QString stepKey = stepObj.value("key").toString();
    const QString rawStepTitle = stepObj.value("title").toString();
    const QString rawBody      = stepObj.value("body").toString();

    if (stepKey.isEmpty()) {
        step.title = rawStepTitle;
        step.body  = rawBody;
    } else {
        const QString keyPrefix = id + QLatin1Char('.') + stepKey + QLatin1Char('.');
        step.title = ExerciseTourResources::translate(keyPrefix + QStringLiteral("title"), rawStepTitle);
        step.body  = ExerciseTourResources::translate(keyPrefix + QStringLiteral("body"), rawBody);
    }

    step.target = stepObj.value("target").toString();
    step.click  = stepObj.value("click").toVariant().toStringList();
}

QString findCircuit(const QString &tourPath)
{
    QFile file(tourPath);
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    const QString circuit = QJsonDocument::fromJson(file.readAll()).object().value("circuit").toString();
    if (circuit.isEmpty()) {
        return {};
    }

    const QString besideTour = QFileInfo(tourPath).dir().filePath(circuit);
    if (QFileInfo::exists(besideTour)) {
        return besideTour;
    }
    return QDir(InstallRelativePaths::resolve(QStringLiteral("Examples"))).filePath(circuit);
}

} // namespace

TourEngine::TourEngine(QObject *parent)
    : QObject(parent)
    , m_core(&fillTourStepFields,
             {&Settings::tourProgress, &Settings::setTourProgress,
              &Settings::completedTours, &Settings::setCompletedTours})
{
}

bool TourEngine::loadFromResource(const QString &resourcePath)
{
    const bool loaded = m_core.loadFromResource(resourcePath);
    m_circuitPath = loaded ? findCircuit(resourcePath) : QString();
    return loaded;
}

const TourStep &TourEngine::currentStepData() const
{
    return m_core.currentStepData();
}

void TourEngine::start()
{
    if (m_core.start()) {
        emitCurrentStep();
    }
}

void TourEngine::stop()
{
    if (m_core.stop()) {
        emit tourStopped();
    }
}

void TourEngine::goToPreviousStep()
{
    if (m_core.goToPreviousStep()) {
        emitCurrentStep();
    }
}

void TourEngine::advanceStep()
{
    const auto result = m_core.advance();
    if (result.reachedEnd) {
        markCompleted();
        return;
    }
    if (result.advanced) {
        emitCurrentStep();
    }
}

void TourEngine::retranslate()
{
    if (m_core.retranslate()) {
        emit retranslated();
    }
}

void TourEngine::emitCurrentStep()
{
    emit stepChanged(m_core.currentStep(), m_core.totalSteps(), currentStepData());
}

void TourEngine::markCompleted()
{
    m_core.markCompleted();
    emit tourCompleted();
}
