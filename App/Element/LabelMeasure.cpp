// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/LabelMeasure.h"

#include <QtGlobal>

namespace LabelMeasureDetail {

/// The measure LabelMeasure::install() was last given.
const LabelMeasure *current = nullptr;

/// Stands in for the measure a program failed to install.
class NoMeasure final : public LabelMeasure
{
public:
    LabelShape measure(const Element &) const override { return {}; }
    const QFont &font() const override { return m_font; }

private:
    QFont m_font;
};

} // namespace LabelMeasureDetail

void LabelMeasure::install(const LabelMeasure *measure)
{
    LabelMeasureDetail::current = measure;
}

const LabelMeasure &LabelMeasure::installed()
{
    if (LabelMeasureDetail::current) {
        return *LabelMeasureDetail::current;
    }
    // LCOV_EXCL_START -- a program that installs the presenters never gets here
    Q_ASSERT_X(false, "LabelMeasure::installed()", "no LabelMeasure is installed: call installPresenters() first");
    static const LabelMeasureDetail::NoMeasure none;
    return none;
    // LCOV_EXCL_STOP
}
