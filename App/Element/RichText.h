// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief RichText: the formatting a text on the canvas can have, how it is saved, and how it is edited.
 */

#pragma once

#include <functional>
#include <optional>
#include <variant>

#include <QColor>
#include <QList>
#include <QObject>
#include <QRectF>
#include <QString>
#include <QSyntaxHighlighter>

class QTextCursor;
class QTextDocument;

/**
 * \namespace RichText
 * \brief Formatted text: paragraphs in four styles, lists, and tables.
 *
 * \details Content is the text itself. It can be written into a QTextDocument, where the user edits
 * it, and read back. The document only holds what the user chose, such as "bold", "Heading" or
 * "Blue". The sizes and the shades of the theme are added by Look, which leaves the document and
 * its undo steps alone.
 *
 * Files and the clipboard use a small part of HTML, well-formed as XML:
 *
 * | Tag | Meaning |
 * | --- | --- |
 * | `h1`, `h2`, `p`, `p class="small"` | Paragraph in the style Title, Heading, Normal or Small |
 * | `ul`, `ol`, `li` | Lists. `li` takes `class="title"`, `"heading"` or `"small"` |
 * | `table`, `tr`, `td` | Table. `border="1"` shows its lines, and `th` in the first row makes it a heading |
 * | `b`, `i`, `u`, `sub`, `sup`, `br` | As in HTML |
 * | `span class="blue"` | One of ThemeAttributes::annotationColorNames(), in lower case |
 *
 * Paragraphs and list items take `align="center"` or `align="right"`. The words of unknown tags
 * are kept, without the tag.
 */
namespace RichText {
Q_NAMESPACE

/// Paragraph styles offered to the user. Saved by name.
enum class Style { Title, Heading, Normal, Small };
Q_ENUM_NS(Style)

enum class ListKind { None, Bullets, Numbers };
enum class Alignment { Left, Center, Right };
enum class Script { None, Sub, Super };

/// Words that look the same.
struct Run {
    QString text;
    QString color = {}; ///< Name of an annotation color, or empty for the color of the whole element.
    bool bold = false;
    bool italic = false;
    bool underline = false;
    Script script = Script::None;

    bool operator==(const Run &other) const = default;
};

struct Paragraph {
    QList<Run> runs = {};
    Style style = Style::Normal;
    Alignment alignment = Alignment::Left;
    ListKind list = ListKind::None;
    bool startsList = false; ///< Starts another list right after one of the same kind.

    bool operator==(const Paragraph &other) const = default;
};

struct Table {
    using Cell = QList<Paragraph>;

    QList<QList<Cell>> rows; ///< All rows have the same number of cells.
    bool header = false;     ///< The first row is a heading.
    bool lines = false;

    bool operator==(const Table &other) const = default;
};

using Block = std::variant<Paragraph, Table>;

/// A whole text. It starts and ends with a paragraph, and has one between two tables; those are
/// not shown while they are empty.
using Content = QList<Block>;

// --- Styles ---

int pixelSize(Style style);
/// Returns \c true for the styles whose words are always bold.
bool isBold(Style style);

// --- Conversions ---

Content fromPlainText(const QString &text, Style style);
/// Returns only the words, with a line for each paragraph and tabs between the cells of a table.
QString toPlainText(const Content &content);
/// Returns \c true if toPlainText() and mainStyle() are enough to describe \a content.
bool isPlain(const Content &content);

/// Reads the HTML described above. Returns nothing if it isn't well-formed.
std::optional<Content> fromHtml(const QString &html);
QString toHtml(const Content &content);

/// Reads HTML from another program, keeping only the formatting that exists here.
Content fromPastedHtml(const QString &html);

Content fromDocument(const QTextDocument &document);
Content fromSelection(const QTextCursor &cursor);
/// Replaces everything in \a document, and its undo steps.
void toDocument(const Content &content, QTextDocument &document);

/// Corrects the numbers of the lists and the space above the headings, as a part of the last edit
/// block.
/// The functions below do it themselves: it is for the edits that Qt makes, such as deleting.
/// Not inside an edit block with a new table, which Qt only finds when the block ends.
void settle(QTextDocument &document);

/// The style of most words.
Style mainStyle(const Content &content);
/// Changes the style of every paragraph to what \a change returns for it.
void changeStyles(Content &content, const std::function<Style(Style)> &change);

// --- Editing ---

/// What a toolbar shows for the selection, or for the place where the user types.
struct State {
    std::optional<Style> style; ///< Nothing if the paragraphs differ.
    std::optional<QString> color; ///< Nothing if the words differ.
    std::optional<Alignment> alignment; ///< Nothing if the paragraphs differ.
    ListKind list = ListKind::None;
    Script script = Script::None;
    bool bold = false;
    bool alwaysBold = false; ///< The words are bold because of the style, so this can't be changed.
    bool italic = false;
    bool underline = false;
    bool inTable = false;
    bool tableHeader = false;
    bool tableLines = false;

    bool operator==(const State &other) const = default;
};

State stateAt(const QTextCursor &cursor);

/// Returns where to show the text cursor when it is in the empty paragraph above or below a table.
/// That one takes no space, and Qt draws its text cursor over the border of the table.
QRectF barBesideTable(const QTextCursor &cursor);

// These act on the selection. Without one, those about words set how the next typed words look,
// and those about paragraphs change the one with the cursor.
void setBold(QTextCursor &cursor, bool bold);
void setItalic(QTextCursor &cursor, bool italic);
void setUnderline(QTextCursor &cursor, bool underline);
void setScript(QTextCursor &cursor, Script script);
/// An empty \a color, or "Default", is the color of the whole element.
void setColor(QTextCursor &cursor, const QString &color);
void setStyle(QTextCursor &cursor, Style style);
void setAlignment(QTextCursor &cursor, Alignment alignment);
void setList(QTextCursor &cursor, ListKind kind);

/// Replaces the selection. A single paragraph takes the style of the one it goes into.
void insert(QTextCursor &cursor, Content content);
/// What Enter does: a paragraph after a heading is a normal one, and an empty item ends its list.
void insertParagraph(QTextCursor &cursor);
/// What Backspace does at the start of a list item. Returns \c false anywhere else.
bool leaveListAtStart(QTextCursor &cursor);

/// Inserts an empty table and puts the cursor in its first cell. Does nothing inside a table.
void insertTable(QTextCursor &cursor, int rows, int columns);
/// Moves to the next cell, adding a row after the last one. Returns \c false outside a table.
bool goToNextCell(QTextCursor &cursor);
bool goToPreviousCell(QTextCursor &cursor);

// These do nothing outside a table. The ones that remove act on every selected row or column.
void addRow(QTextCursor &cursor, bool below);
void addColumn(QTextCursor &cursor, bool atRight);
void removeRows(QTextCursor &cursor);
void removeColumns(QTextCursor &cursor);
void removeTable(QTextCursor &cursor);
void setTableHeader(QTextCursor &cursor, bool header);
void setTableLines(QTextCursor &cursor, bool lines);

/**
 * \class Look
 * \brief Gives the words of a document the size of their style and the shades of the theme.
 *
 * \details Call rehighlight() when the theme changes.
 */
class Look : public QSyntaxHighlighter
{
    Q_OBJECT

public:
    /// \a ink returns the shade for the name of an annotation color.
    Look(QTextDocument *document, std::function<QColor(const QString &)> ink);

protected:
    void highlightBlock(const QString &text) override;

private:
    std::function<QColor(const QString &)> m_ink;
};

} // namespace RichText
