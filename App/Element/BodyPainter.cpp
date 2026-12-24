// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/BodyPainter.h"

#include <QtGlobal>

namespace BodyPainterDetail {

/// The painter BodyPainter::install() was last given.
const BodyPainter *current = nullptr;

/// Stands in for the painter a program failed to install.
class NoPainter final : public BodyPainter
{
public:
    void paint(QPainter &, const Element &) const override {}
};

} // namespace BodyPainterDetail

void BodyPainter::install(const BodyPainter *painter)
{
    BodyPainterDetail::current = painter;
}

const BodyPainter &BodyPainter::installed()
{
    if (BodyPainterDetail::current) {
        return *BodyPainterDetail::current;
    }
    // LCOV_EXCL_START -- a program that installs the presenters never gets here
    Q_ASSERT_X(false, "BodyPainter::installed()", "no BodyPainter is installed: call installPresenters() first");
    static const BodyPainterDetail::NoPainter none;
    return none;
    // LCOV_EXCL_STOP
}
