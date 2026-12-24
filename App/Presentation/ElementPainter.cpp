// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Presentation/ElementPainter.h"

#include <QPainter>
#include <QPen>

#include "App/Core/ThemeManager.h"
#include "App/Element/BodyPainter.h"
#include "App/Element/Element.h"
#include "App/Presentation/ElementPresenter.h"

namespace ElementPainterDetail {

/// Draws the selection of \a element: a rectangle over its outline, its corners rounded about as a body's are and its
/// line thin.
void paintSelection(QPainter &painter, const Element &element, const ThemeAttributes &theme)
{
    painter.save();
    painter.setPen(QPen(theme.m_selectionPen, 0.5));
    painter.setBrush(theme.m_selectionBrush);
    painter.drawRoundedRect(element.outlineRect(), 5, 5);
    painter.restore();
}

/// ElementPainter::inCurrentTheme().
class ItemPainter final : public BodyPainter
{
public:
    void paint(QPainter &painter, const Element &element) const override
    {
        ElementPainter::paint(painter, element, ThemeManager::attributes());
    }
};

} // namespace ElementPainterDetail

void ElementPainter::paint(QPainter &painter, const Element &element, const ThemeAttributes &theme)
{
    if (element.isSelected()) {
        ElementPainterDetail::paintSelection(painter, element, theme);
    }
    ElementPresenter::of(element.elementType()).paintBody(painter, element, BodyContext{theme});
}

const BodyPainter &ElementPainter::inCurrentTheme()
{
    static const ElementPainterDetail::ItemPainter painter;
    return painter;
}
