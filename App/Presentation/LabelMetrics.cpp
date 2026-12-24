// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Presentation/LabelMetrics.h"

#include <algorithm>

#include <QFont>
#include <QPointF>
#include <QString>
#include <QTextLayout>

const QFont &LabelMetrics::font()
{
    // One font for the whole program, as making one asks fontconfig for its family
    static const QFont labels = [] {
        // The family by its real name: one the platform lacks, as most lack "Sans Serif", has Qt build its table of
        // every family's aliases for the first label
        QFont sansSerif;
        sansSerif.setStyleHint(QFont::SansSerif);
        QFont bold(sansSerif.defaultFamily());
        bold.setBold(true);
        return bold;
    }();
    return labels;
}

QRectF LabelMetrics::layOut(QTextLayout &layout)
{
    layout.setCacheEnabled(true);
    layout.beginLayout();
    while (layout.createLine().isValid()) {
    }
    layout.endLayout();

    // A line has its text, and so its size, only once the next one is made or the layout has ended
    QSizeF filled(0, 0);
    for (int i = 0; i < layout.lineCount(); ++i) {
        QTextLine line = layout.lineAt(i);
        line.setPosition({0, filled.height()});
        filled = {std::max(filled.width(), line.naturalTextWidth()), filled.height() + line.height()};
    }
    return {QPointF(0, 0), filled};
}

QSizeF LabelMetrics::size(const QString &text)
{
    if (text.isEmpty()) {
        return {};
    }
    // A layout breaks a line at this separator, not at a line feed
    QTextLayout layout(QString(text).replace(u'\n', QChar::LineSeparator), font());
    return layOut(layout).size();
}
