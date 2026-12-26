// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <functional>

#include <QRect>
#include <QWidget>

class QFrame;

#include "App/Tour/TourStep.h"

class QLabel;
class QMimeData;
class QPushButton;
class TourEngine;

/// Full-window overlay for the guided interface tour.
///
/// Dims the entire centralWidget area and punches a spotlight hole over the
/// target widget.  A floating callout panel shows the step title, body text,
/// and Prev/Next navigation buttons.
///
/// The hole also lets the mouse through, so a step can ask the user to try what it
/// shows. The rest of the window can't be clicked, but a part dragged out of the hole can
/// be dropped there.
class TourOverlay : public QWidget
{
    Q_OBJECT
    friend class TestMainWindowGui;
    friend class TestTourEngine;

public:
    using TargetResolver = std::function<QRect(const QString &targetId)>;

    explicit TourOverlay(TourEngine *engine, QWidget *parent = nullptr);

    /// Registers a callback that maps a target-id string to a highlight rect
    /// in the overlay's local coordinate space.  Called once after construction.
    void setTargetResolver(TargetResolver resolver);

    /// Re-parents the overlay to \a newParent and reinstalls the resize event filter.
    void setParentWindow(QWidget *newParent);

public slots:
    void onStepChanged(int step, int total, const TourStep &stepData);
    void onTourFinished();
    void onRetranslated();

    /// Follows the target after something moved or resized it.
    void refreshTarget();

signals:
    void closeRequested();

protected:
    void paintEvent(QPaintEvent *event) override;
    bool eventFilter(QObject *obj, QEvent *event) override;
    void dragEnterEvent(QDragEnterEvent *event) override;

private:
    void setupUi();
    /// Gives the callout the height that its texts need at its fixed width.
    void fitCallout();
    void repositionCallout();

    /// Returns where the current target is, or an empty rectangle if it has none.
    QRect resolveTarget() const;

    /// Opens the hole for the mouse over the highlighted area.
    void updateMask();

    /// Paints the widgets below this overlay again, where it doesn't cover them anymore.
    void repaintBelow(const QRegion &uncovered);

    /// Lets a drag reach the widgets below until \a draggedData is deleted, which is when it ends.
    void stepAsideFor(const QMimeData *draggedData);

    TourEngine     *m_engine          = nullptr;
    TargetResolver  m_resolver;
    QString         m_currentTarget;
    QRect           m_highlightRect;
    QColor          m_dimColor;
    QColor          m_spotlightColor;

    // Callout panel (child of this overlay)
    QFrame      *m_callout        = nullptr;
    QLabel      *m_stepCounter    = nullptr;
    QLabel      *m_titleLabel     = nullptr;
    QLabel      *m_bodyLabel      = nullptr;
    QPushButton *m_prevButton     = nullptr;
    QPushButton *m_nextButton     = nullptr;
    QPushButton *m_closeButton    = nullptr;

    void applyTheme();

    /// Scales a \a basePx literal (tuned against a 13px baseline) by the application's current
    /// font size, so this overlay's text respects an OS/Qt font-scale accessibility setting
    /// instead of staying visually frozen at a fixed pixel size.
    static int scaledFontPx(int basePx);
};
