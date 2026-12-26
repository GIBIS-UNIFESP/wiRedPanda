// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Graphic element for a block of text on the canvas (no simulation).
 */

#pragma once

#include <QTextCursor>

#include "App/Element/GraphicElement.h"
#include "App/Element/RichText.h"

class AnnotationHandle;
class QGraphicsTextItem;

/**
 * \class Text
 * \brief Block of text used to explain a circuit: a title, a paragraph or a note.
 *
 * \details Has no ports and is excluded from simulation. The user types and formats the text
 * directly on the canvas (see RichText). It wraps at a width set by dragging the handle on the
 * right side. The element's label has the same words without formatting, and setting another
 * label replaces the text.
 *
 * The text starts 64 px below the element's position, where the label of every other element
 * goes. Texts used to be drawn as such a label, so keeping that point leaves the ones in older
 * files where they were, and lets older versions show new files correctly.
 */
class Text : public GraphicElement
{
    Q_OBJECT
    friend class TestGraphicElement;

public:
    using Style = RichText::Style;

    /// Width values with a special meaning; any other value is a width in pixels.
    static constexpr qreal kAutoWidth = 0.0;   ///< As wide as the text, up to a readable limit.
    static constexpr qreal kSingleLine = -1.0; ///< Never wraps, like the texts of older versions.

    /// Constructs a Text element.
    explicit Text(QGraphicsItem *parent = nullptr);

    // --- Content ---

    /// Returns the text with its formatting. While the user edits it, this is still the old one.
    const RichText::Content &content() const { return m_content; }
    void setContent(const RichText::Content &content);

    /// Returns the style of most of the text.
    Style style() const { return RichText::mainStyle(m_content); }
    /// Gives \a style to the whole text.
    void setStyle(Style style);
    /// Makes every paragraph \a steps styles larger. Those that are already a title stay so.
    void enlarge(int steps);

    // --- Appearance ---

    /// Returns \c true if the text is drawn over a colored background, like a note.
    bool hasBackground() const { return m_background; }
    void setBackground(bool background);

    qreal textWidth() const { return m_textWidth; }
    void setTextWidth(qreal width);

    QString color() const override { return m_color; }
    void setColor(const QString &color) override;
    QStringList availableColors() const override;
    bool hasTextStyle() const override { return true; }

    // --- Editing on the canvas ---

    /// Shows the text cursor and gives the keyboard to this text.
    void startEditing();

    /// Leaves the editing mode, and returns the text as typed. It doesn't become the content.
    RichText::Content stopEditing();

    bool isEditing() const { return m_editing; }

    /// The place where the user is typing, or the selection.
    QTextCursor textCursor() const;
    void setTextCursor(const QTextCursor &cursor);
    /// Returns the area of the text cursor, in scene coordinates.
    QRectF cursorSceneRect() const;

    // --- Overrides ---

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    void updateTheme() override;
    void refresh() override {}
    QPointF dropAnchor(const QPointF &grabPoint) const override;
    void saveProperties(QMap<QString, QVariant> &map) const override;
    void loadProperties(const QMap<QString, QVariant> &map) override;

signals:
    /// Emitted when the user is done typing: Esc, Ctrl+Enter, or a click elsewhere.
    void editingFinished();

    /// Emitted during an edit when the text, its formatting or the selection may have changed.
    void editingChanged();

protected:
    void labelContentChanged() override;
    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;

private:
    /// Recomputes the wrapping and the size after any change to the text or its appearance.
    void updateLayout();
    void createHandle();

    QGraphicsTextItem *m_body = nullptr; ///< Draws the text, and is the editor while typing.
    RichText::Look *m_look = nullptr;    ///< Belongs to the document of m_body.
    RichText::Content m_content = RichText::fromPlainText({}, Style::Normal);
    QGraphicsSimpleTextItem *m_emptyHint = nullptr;
    AnnotationHandle *m_widthHandle = nullptr;
    QByteArray m_stateBeforeDrag;
    QRectF m_frame; ///< Area of the text and its margins, in local coordinates.

    QString m_color = QStringLiteral("Default");
    qreal m_textWidth = kAutoWidth;
    qreal m_widthBeforeDrag = kAutoWidth;
    bool m_background = false;
    bool m_editing = false;
    bool m_updatingLayout = false;
};
