// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/GraphicElements/Text.h"

#include <QFont>

#include "App/Core/ThemeManager.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/ElementInfo.h"

template<>
struct ElementInfo<ElementType::Text> {
    static constexpr ElementConstraints constraints{
        .type = ElementType::Text,
        .group = ElementGroup::Other,
        .hasLabel = true,
    };
    static_assert(validate(constraints));

    static ElementTypeDescriptor describe()
    {
        auto descriptor = descriptorFromConstraints(constraints);
        descriptor.pixmapPath = []{ return QStringLiteral(":/Components/Misc/text.png"); };
        descriptor.titleText = QT_TRANSLATE_NOOP("Text", "TEXT");
        descriptor.translatedName = QT_TRANSLATE_NOOP("Text", "Text");
        descriptor.trContext = "Text";
        // The transparent placeholder, under the label and the empty text's hint (labelContentChanged()); an older
        // file's second position named a picture nothing showed
        descriptor.appearanceSlots = {{"body", ":/Components/Misc/no_text.png"}};
        descriptor.appearancePositions = {"body", "text"};
        // Text is decorative and excluded from simulation.
        return descriptor;
    } // LCOV_EXCL_LINE — recurring pattern 1: compiler-generated cleanup for the returned ElementTypeDescriptor's QString/QStringList members, never reached after the return above.

    static inline const bool registered = []() {
        ElementTypeDescriptor::add(describe());
        ElementFactory::registerCreator(constraints.type, [] { return new Text(); });
        return true;
    }();
};

// Text is a purely decorative annotation element with no ports and no simulation role.
Text::Text(QGraphicsItem *parent)
    : Element(ElementType::Text, parent)
{
    QFont hintFont = m_emptyHint->font();
    hintFont.setItalic(true);
    m_emptyHint->setFont(hintFont);
    // Matches the default label anchor (Element's own constructor, since Text never
    // calls setLabelAnchor() to override it) -- the hint stands in for the label until there's
    // real content to show.
    m_emptyHint->setPos(0, 64);
    retranslateHint();
    updateTheme();
    labelContentChanged(); // a fresh Text starts with an empty label -- show the hint explicitly
                            // rather than relying on QGraphicsSimpleTextItem's default visibility
}

QRectF Text::measureBoundingRect() const
{
    return Element::measureBoundingRect().united(childrenBoundingRect());
}

void Text::updateTheme()
{
    Element::updateTheme();

    // A faded, italic variant of the label color -- distinguishable from real content at a
    // glance, but not so loud it reads as an actual (empty) label.
    QColor hintColor = ThemeManager::attributes().m_elementLabelColor;
    hintColor.setAlpha(140);
    m_emptyHint->setBrush(hintColor);
}

void Text::languageChanged()
{
    retranslateHint();
}

void Text::labelContentChanged()
{
    m_emptyHint->setVisible(label().isEmpty());
}

void Text::retranslateHint()
{
    // The hint's width feeds the bounds through childrenBoundingRect().
    m_emptyHint->setText(tr("Double-click to add text"));
    pictureChanged();
}
