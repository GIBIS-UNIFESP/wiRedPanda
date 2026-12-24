// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/BodyMeasure.h"

#include <QtGlobal>

namespace BodyMeasureDetail {

/// The measure BodyMeasure::install() was last given.
const BodyMeasure *current = nullptr;

/// Stands in for the measure a program failed to install.
class NoMeasure final : public BodyMeasure
{
public:
    BodyShape measure(const Element &) const override { return {}; }
};

} // namespace BodyMeasureDetail

void BodyMeasure::install(const BodyMeasure *measure)
{
    BodyMeasureDetail::current = measure;
}

const BodyMeasure &BodyMeasure::installed()
{
    if (BodyMeasureDetail::current) {
        return *BodyMeasureDetail::current;
    }
    // LCOV_EXCL_START -- a program that installs the presenters never gets here
    Q_ASSERT_X(false, "BodyMeasure::installed()", "no BodyMeasure is installed: call installPresenters() first");
    static const BodyMeasureDetail::NoMeasure none;
    return none;
    // LCOV_EXCL_STOP
}
