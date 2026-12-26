// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Tour/TourOverlay.h"

#include <algorithm>

#include <QApplication>
#include <QDragEnterEvent>
#include <QEvent>
#include <QFontInfo>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QMimeData>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QPushButton>
#include <QVBoxLayout>

#include "App/Core/ThemeManager.h"
#include "App/Tour/TourEngine.h"

static constexpr int kCalloutWidth   = 360;
static constexpr int kSpotlightPad   = 6;
static constexpr int kCalloutMargin  = 12;

TourOverlay::TourOverlay(TourEngine *engine, QWidget *parent)
    : QWidget(parent)
    , m_engine(engine)
{
    // Cover the entire parent from the start
    if (parent) {
        resize(parent->size());
        parent->installEventFilter(this);
    }

    setupUi();
    setAcceptDrops(true);

    connect(&ThemeManager::instance(), &ThemeManager::themeChanged, this, &TourOverlay::applyTheme);
}

void TourOverlay::setTargetResolver(TargetResolver resolver)
{
    m_resolver = std::move(resolver);
}

void TourOverlay::setParentWindow(QWidget *newParent)
{
    if (parentWidget()) {
        parentWidget()->removeEventFilter(this);
    }
    setParent(newParent);
    if (newParent) {
        resize(newParent->size());
        newParent->installEventFilter(this);
    }
}

void TourOverlay::setupUi()
{
    // --- Callout panel ---
    m_callout = new QFrame(this);
    m_callout->setFixedWidth(kCalloutWidth);

    auto *layout = new QVBoxLayout(m_callout);
    layout->setContentsMargins(14, 14, 14, 14);
    layout->setSpacing(8);

    // Top row: step counter
    auto *topRow = new QHBoxLayout;
    m_stepCounter = new QLabel(m_callout);
    topRow->addWidget(m_stepCounter);
    topRow->addStretch();
    layout->addLayout(topRow);

    m_titleLabel = new QLabel(m_callout);
    m_titleLabel->setWordWrap(true);
    layout->addWidget(m_titleLabel);

    m_bodyLabel = new QLabel(m_callout);
    m_bodyLabel->setWordWrap(true);
    layout->addWidget(m_bodyLabel);

    // Navigation row: [Exit] [← Back] ←stretch→ [Next →]
    auto *btnRow = new QHBoxLayout;
    btnRow->setSpacing(6);

    m_closeButton = new QPushButton(tr("Exit"), m_callout);
    m_closeButton->setToolTip(tr("Stop the tour"));

    m_prevButton = new QPushButton(tr("← Back"), m_callout);

    m_nextButton = new QPushButton(tr("Next →"), m_callout);

    btnRow->addWidget(m_closeButton);
    btnRow->addWidget(m_prevButton);
    btnRow->addStretch();
    btnRow->addWidget(m_nextButton);
    layout->addLayout(btnRow);

    fitCallout();

    connect(m_closeButton, &QPushButton::clicked, this, &TourOverlay::closeRequested);
    connect(m_prevButton,  &QPushButton::clicked, this, [this] { m_engine->goToPreviousStep(); });
    connect(m_nextButton,  &QPushButton::clicked, this, [this] { m_engine->advanceStep(); });

    applyTheme();
}

int TourOverlay::scaledFontPx(int basePx)
{
    constexpr int baselinePx = 13;
    const int currentPx = QFontInfo(QApplication::font()).pixelSize();
    return qRound(static_cast<double>(basePx) * currentPx / baselinePx);
}

void TourOverlay::applyTheme()
{
    const bool dark = (ThemeManager::effectiveTheme() == Theme::Dark);
    const int navFontPx = scaledFontPx(13);
    const int counterFontPx = scaledFontPx(12);
    const int titleFontPx = scaledFontPx(16);
    const int bodyFontPx = scaledFontPx(14);

    if (dark) {
        m_dimColor       = QColor(0, 0, 0, 160);
        m_spotlightColor = QColor(255, 200, 50, 220);

        m_callout->setStyleSheet(
            QString("QFrame { background: rgba(20,20,20,240); border: 1px solid rgba(255,200,50,120); border-radius: 8px; } QLabel { background: transparent; border: none; } QPushButton { border-radius: 4px; padding: 4px 12px; font-size: %1px; }").arg(navFontPx)
        );
        m_stepCounter->setStyleSheet(QString("color: rgba(255,200,50,200); font-size: %1px;").arg(counterFontPx));
        m_titleLabel->setStyleSheet(QString("color: white; font-size: %1px; font-weight: bold;").arg(titleFontPx));
        m_bodyLabel->setStyleSheet(QString("color: rgba(220,220,220,230); font-size: %1px;").arg(bodyFontPx));

        const QString navStyle =
            QString("QPushButton { color: white; background: rgba(255,255,255,40); border: 1px solid rgba(255,255,255,80); border-radius: 4px; padding: 4px 12px; font-size: %1px; } QPushButton:hover { background: rgba(255,255,255,60); } QPushButton:disabled { color: rgba(255,255,255,80); background: rgba(80,80,80,60); }").arg(navFontPx);
        m_closeButton->setStyleSheet(navStyle);
        m_prevButton->setStyleSheet(navStyle);
        m_nextButton->setStyleSheet(
            QString("QPushButton { color: white; background: rgba(255,160,20,200); border: 1px solid rgba(255,200,50,150); border-radius: 4px; padding: 4px 12px; font-size: %1px; } QPushButton:hover { background: rgba(255,180,40,230); }").arg(navFontPx));
    } else {
        m_dimColor       = QColor(0, 0, 0, 90);
        m_spotlightColor = QColor(0, 120, 210, 220);

        m_callout->setStyleSheet(
            QString("QFrame { background: rgba(255,255,255,240); border: 1px solid rgba(0,100,200,150); border-radius: 8px; } QLabel { background: transparent; border: none; } QPushButton { border-radius: 4px; padding: 4px 12px; font-size: %1px; }").arg(navFontPx)
        );
        m_stepCounter->setStyleSheet(QString("color: rgba(0,100,200,200); font-size: %1px;").arg(counterFontPx));
        m_titleLabel->setStyleSheet(QString("color: rgb(20,20,20); font-size: %1px; font-weight: bold;").arg(titleFontPx));
        m_bodyLabel->setStyleSheet(QString("color: rgba(50,50,50,230); font-size: %1px;").arg(bodyFontPx));

        const QString navStyle =
            QString("QPushButton { color: rgb(20,20,20); background: rgba(0,0,0,20); border: 1px solid rgba(0,0,0,80); border-radius: 4px; padding: 4px 12px; font-size: %1px; } QPushButton:hover { background: rgba(0,0,0,40); } QPushButton:disabled { color: rgba(0,0,0,60); background: rgba(0,0,0,10); }").arg(navFontPx);
        m_closeButton->setStyleSheet(navStyle);
        m_prevButton->setStyleSheet(navStyle);
        m_nextButton->setStyleSheet(
            QString("QPushButton { color: white; background: rgba(0,120,210,200); border: 1px solid rgba(0,100,200,150); border-radius: 4px; padding: 4px 12px; font-size: %1px; } QPushButton:hover { background: rgba(0,140,230,230); }").arg(navFontPx));
    }

    update();
}

bool TourOverlay::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == parentWidget() && event->type() == QEvent::Resize) {
        resize(parentWidget()->size());
        repositionCallout();
        updateMask();
    }
    return QWidget::eventFilter(obj, event);
}

QRect TourOverlay::resolveTarget() const
{
    if (!m_resolver || m_currentTarget.isEmpty() || m_currentTarget == "none") {
        return {};
    }
    return m_resolver(m_currentTarget);
}

void TourOverlay::refreshTarget()
{
    m_highlightRect = resolveTarget();
    repositionCallout();
    updateMask();
    update();
}

void TourOverlay::updateMask()
{
    const QRegion before = mask().isEmpty() ? QRegion(rect()) : mask();
    if (m_highlightRect.isEmpty()) {
        clearMask();
        return;
    }

    // A widget doesn't get the mouse outside its mask. The callout may be over the target.
    const QRegion after = QRegion(rect()).subtracted(m_highlightRect).united(m_callout->geometry());
    setMask(after);
    repaintBelow(before.subtracted(after));
}

void TourOverlay::repaintBelow(const QRegion &uncovered)
{
    if (!parentWidget() || uncovered.isEmpty()) {
        return;
    }

    // Qt tells only the parent about what a mask uncovers, but its other children are what is seen there
    const auto widgets = parentWidget()->findChildren<QWidget *>();
    for (auto *widget : widgets) {
        if (widget != this && !isAncestorOf(widget) && widget->window() == window() && widget->isVisible()) {
            widget->update(uncovered.translated(-widget->mapTo(parentWidget(), QPoint(0, 0)) + pos()));
        }
    }
}

void TourOverlay::dragEnterEvent(QDragEnterEvent *event)
{
    // The overlay itself takes nothing. The next move finds what is below it.
    event->ignore();

    // Nothing tells when a drag from another program ends, so those stay blocked
    if (event->source()) {
        stepAsideFor(event->mimeData());
    }
}

void TourOverlay::stepAsideFor(const QMimeData *draggedData)
{
    setAttribute(Qt::WA_TransparentForMouseEvents, true);
    connect(draggedData, &QObject::destroyed, this, [this] {
        setAttribute(Qt::WA_TransparentForMouseEvents, false);
    });
}

void TourOverlay::onStepChanged(int step, int total, const TourStep &stepData)
{
    m_callout->hide();

    m_stepCounter->setText(tr("Step %1 of %2").arg(step + 1).arg(total));
    m_titleLabel->setText(stepData.title);
    m_bodyLabel->setText(stepData.body);

    m_prevButton->setEnabled(step > 0);
    m_nextButton->setText(step == total - 1 ? tr("Finish") : tr("Next →"));

    m_currentTarget = stepData.target;
    m_highlightRect = resolveTarget();

    fitCallout();
    repositionCallout();
    updateMask();
    // Use update() (deferred) instead of repaint() (synchronous) so that all
    // pending QEvent::LayoutRequest events are processed before paintEvent
    // re-resolves the spotlight geometry.
    update();
    m_callout->show();
}

void TourOverlay::onRetranslated()
{
    const TourStep &stepData = m_engine->currentStepData();
    const int step  = m_engine->currentStep();
    const int total = m_engine->totalSteps();

    m_stepCounter->setText(tr("Step %1 of %2").arg(step + 1).arg(total));
    m_titleLabel->setText(stepData.title);
    m_bodyLabel->setText(stepData.body);
    m_nextButton->setText(step == total - 1 ? tr("Finish") : tr("Next →"));

    m_closeButton->setText(tr("Exit"));
    m_closeButton->setToolTip(tr("Stop the tour"));
    m_prevButton->setText(tr("← Back"));

    fitCallout();
    refreshTarget(); // The texts of the target can also have a new size
}

void TourOverlay::onTourFinished()
{
    hide();
    emit closeRequested();
}

void TourOverlay::fitCallout()
{
    // The style sheets set the fonts, and only polished widgets have them
    const auto children = m_callout->findChildren<QWidget *>();
    for (auto *child : children) {
        child->ensurePolished();
        child->updateGeometry();
    }
    auto *layout = m_callout->layout();
    layout->invalidate();
    layout->activate(); // Also forgets the sizes in the rows of the layout

    // Without any text that wraps, the layout has no height for a width
    const int height = layout->hasHeightForWidth() ? layout->totalHeightForWidth(kCalloutWidth) : layout->totalSizeHint().height();
    m_callout->resize(kCalloutWidth, height);
}

void TourOverlay::repositionCallout()
{
    const int pad = kCalloutMargin;
    const int cw  = m_callout->width();
    const int ch  = m_callout->height();
    const int ow  = width();
    const int oh  = height();

    if (m_highlightRect.isEmpty()) {
        // Center the callout in the overlay
        m_callout->move((ow - cw) / 2, (oh - ch) / 2);
        return;
    }

    const QRect spot = m_highlightRect.adjusted(-kSpotlightPad, -kSpotlightPad,
                                                 kSpotlightPad, kSpotlightPad);

    const auto place = [&](const int x, const int y) {
        m_callout->move(qBound(pad, x, std::max(pad, ow - cw - pad)), qBound(pad, y, std::max(pad, oh - ch - pad)));
    };
    const int centeredX = spot.left() + (spot.width() - cw) / 2;
    const int centeredY = (oh - ch) / 2;

    if (spot.bottom() + ch + 2 * pad <= oh) {
        place(centeredX, spot.bottom() + pad);
    } else if (spot.top() - ch - 2 * pad >= 0) {
        place(centeredX, spot.top() - ch - pad);
    } else if (spot.right() + cw + 2 * pad <= ow) {
        place(spot.right() + pad, centeredY);
    } else if (spot.left() - cw - 2 * pad >= 0) {
        place(spot.left() - cw - pad, centeredY);
    } else {
        // It has to cover a part of the spotlight: a bottom corner, on the side with more room
        const bool onTheLeft = spot.left() > ow - spot.right();
        place(onTheLeft ? 0 : ow, oh);
    }
}

void TourOverlay::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    // Re-resolve at paint time: Qt guarantees all QEvent::LayoutRequest events
    // are processed before paintEvent fires, so the geometry is always settled.
    if (const QRect liveRect = resolveTarget(); liveRect != m_highlightRect) {
        m_highlightRect = liveRect;
        repositionCallout();
        // The mask can't change while painting, and this may be painting only a part of the overlay
        QMetaObject::invokeMethod(this, &TourOverlay::refreshTarget, Qt::QueuedConnection);
    }

    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    if (m_highlightRect.isEmpty()) {
        p.fillRect(rect(), m_dimColor);
        return;
    }

    const QRect spot = m_highlightRect.adjusted(-kSpotlightPad, -kSpotlightPad,
                                                 kSpotlightPad, kSpotlightPad);

    QPainterPath full;
    full.addRect(rect());
    QPainterPath hole;
    hole.addRoundedRect(spot, 6, 6);
    p.fillPath(full.subtracted(hole), m_dimColor);

    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(m_spotlightColor, 2));
    p.drawRoundedRect(spot, 6, 6);
}
