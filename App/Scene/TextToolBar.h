// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief TextToolBar: the formatting buttons shown above a text while the user edits it.
 */

#pragma once

#include <functional>

#include <QPointer>
#include <QWidget>

#include "App/Element/RichText.h"

class GraphicsView;
class QBoxLayout;
class QMenu;
class QTextCursor;
class Text;
class TextToolButton;

/**
 * \class TextToolBar
 * \brief Floating toolbar that formats the text being edited on the canvas.
 *
 * \details Acts on the selection, or on the place where the user is typing. It keeps its size at
 * any zoom, and follows the text when the canvas moves. On a narrow canvas its buttons are in two
 * rows. It never takes the keyboard, because the edit ends when the text loses it.
 */
class TextToolBar : public QWidget
{
    Q_OBJECT

public:
    /// Shows the toolbar for \a text, which is being edited in \a view.
    TextToolBar(Text *text, GraphicsView *view);
    ~TextToolBar() override;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    // A click between two buttons must not reach the canvas, nor the wheel zoom it
    void mousePressEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private:
    using Edit = std::function<void(QTextCursor &)>;

    /// Runs \a edit on the text cursor.
    void apply(const Edit &edit);
    /// Shows the formatting of the selection in the buttons.
    void refresh();
    /// Places the toolbar above the text or, without space there, where it covers the least.
    void place();

    /// Starts a part of the toolbar that can be a row by itself. What is added next goes in it.
    void addPart();
    TextToolButton *addButton(const QString &name, const QString &toolTip);
    void addSeparator();
    QMenu *createStyleMenu();
    QMenu *createColorMenu();
    QMenu *createAlignmentMenu();
    /// Offers a new table or, inside one, what can be done with it.
    void fillTableMenu(QMenu *menu);

    QPointer<Text> m_text;
    QPointer<GraphicsView> m_view;
    RichText::State m_state;

    QBoxLayout *m_parts = nullptr; ///< The parts, side by side or, on a narrow canvas, as rows.
    QBoxLayout *m_part = nullptr;  ///< The last part.
    int m_room = -1;               ///< The width that they are arranged for.

    TextToolButton *m_style = nullptr;
    TextToolButton *m_bold = nullptr;
    TextToolButton *m_italic = nullptr;
    TextToolButton *m_underline = nullptr;
    TextToolButton *m_subscript = nullptr;
    TextToolButton *m_superscript = nullptr;
    TextToolButton *m_color = nullptr;
    TextToolButton *m_bullets = nullptr;
    TextToolButton *m_numbers = nullptr;
    TextToolButton *m_alignment = nullptr;
    TextToolButton *m_table = nullptr;
};
