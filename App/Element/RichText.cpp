// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/RichText.h"

#include <algorithm>
#include <array>
#include <climits>
#include <utility>

#include <QAbstractTextDocumentLayout>
#include <QMarginsF>
#include <QRegularExpression>
#include <QTextBlock>
#include <QTextCursor>
#include <QTextDocument>
#include <QTextList>
#include <QTextTable>
#include <QXmlStreamReader>

#include "App/Core/ThemeManager.h"

namespace RichText {

namespace {

// What the user chose and Qt has no property for
constexpr int kStyleProperty = QTextFormat::UserProperty + 1; ///< Of a paragraph: a Style.
constexpr int kColorProperty = QTextFormat::UserProperty + 2; ///< Of words: the name of a color.

// A damaged file must not make the app build an enormous table
constexpr qsizetype kMaxColumns = 100;
constexpr qsizetype kMaxRows = 1000;

// Grays that can be seen over the canvas of both themes, so a table needs no change with the theme
constexpr qreal kTableSpace = 6;    ///< Above and below a table.
constexpr qreal kHeadingSpace = 10; ///< Above a heading.
constexpr QMarginsF kCellMargins(10, 3, 10, 3);
constexpr QColor kTableLines(145, 145, 145);
constexpr QColor kTableHeader(145, 145, 145, 60);

// --- Names ---

QString styleClass(const Style style)
{
    switch (style) {
    case Style::Title:   return QStringLiteral("title");
    case Style::Heading: return QStringLiteral("heading");
    case Style::Normal:  return {};
    case Style::Small:   return QStringLiteral("small");
    }
    return {};
}

Style styleOfClass(const QString &name)
{
    for (const auto style : {Style::Title, Style::Heading, Style::Small}) {
        if (name.compare(styleClass(style), Qt::CaseInsensitive) == 0) {
            return style;
        }
    }
    return Style::Normal;
}

/// Returns the color as the app spells it, or nothing for an unknown one and for the default.
QString knownColor(const QString &name)
{
    const auto colors = ThemeAttributes::annotationColorNames();
    for (const auto &color : colors) {
        if (color != QLatin1String("Default") && color.compare(name, Qt::CaseInsensitive) == 0) {
            return color;
        }
    }
    return {};
}

// --- Content ---

template<typename Function>
void eachParagraph(Content &content, const Function &function)
{
    for (auto &block : content) {
        if (auto *paragraph = std::get_if<Paragraph>(&block)) {
            function(*paragraph);
            continue;
        }
        for (auto &row : std::get<Table>(block).rows) {
            for (auto &cell : row) {
                std::for_each(cell.begin(), cell.end(), function);
            }
        }
    }
}

bool isEmptyParagraph(const Block &block)
{
    const auto *paragraph = std::get_if<Paragraph>(&block);
    return paragraph && paragraph->runs.isEmpty();
}

/// Removes the characters that can't be saved, and those that Qt uses to mark images and tables.
QString cleaned(const QString &text)
{
    QString result;
    result.reserve(text.size());
    for (qsizetype i = 0; i < text.size(); ++i) {
        const QChar c = text.at(i);
        if (c.isHighSurrogate() && i + 1 < text.size() && text.at(i + 1).isLowSurrogate()) {
            result += c;
            result += text.at(++i);
        } else if (c == QLatin1Char('\n') || c == QLatin1Char('\r') || c == QChar::ParagraphSeparator) {
            result += QChar(QChar::LineSeparator);
        } else if (c == QLatin1Char('\t')
                   || (c.unicode() >= 0x20 && !c.isSurrogate() && !c.isNonCharacter() && c != QChar::ObjectReplacementCharacter)) {
            result += c;
        }
    }
    return result;
}

void normalize(Paragraph &paragraph)
{
    QList<Run> runs;
    for (auto run : std::as_const(paragraph.runs)) {
        run.text = cleaned(run.text);
        run.color = knownColor(run.color);
        if (run.text.isEmpty()) {
            continue;
        }
        if (!runs.isEmpty()) {
            Run previous = runs.constLast();
            previous.text = run.text;
            if (previous == run) {
                runs.last().text += run.text;
                continue;
            }
        }
        runs.append(run);
    }
    paragraph.runs = runs;
}

/// Sets Paragraph::startsList where it has only one possible value. A table is a null pointer.
void normalizeLists(const QList<Paragraph *> &paragraphs)
{
    bool hasNumbers = false;
    ListKind previous = ListKind::None;
    for (auto *paragraph : paragraphs) {
        if (!paragraph) {
            previous = ListKind::None;
            continue;
        }
        switch (paragraph->list) {
        case ListKind::None:
            paragraph->startsList = false;
            break;
        case ListKind::Bullets: // nobody can tell one list of bullets from two
            paragraph->startsList = (previous != ListKind::Bullets);
            break;
        case ListKind::Numbers:
            paragraph->startsList |= !hasNumbers;
            hasNumbers = true;
            break;
        }
        previous = paragraph->list;
    }
}

void normalize(Table &table)
{
    table.rows.resize((std::min)(table.rows.size(), kMaxRows));
    qsizetype columns = 0;
    for (const auto &row : std::as_const(table.rows)) {
        columns = (std::max)(columns, row.size());
    }
    columns = (std::min)(columns, kMaxColumns);
    if (columns == 0) {
        table.rows.clear();
    }

    for (auto &row : table.rows) {
        row.resize(columns);
        for (auto &cell : row) {
            if (cell.isEmpty()) {
                cell.append(Paragraph());
            }
            QList<Paragraph *> paragraphs;
            for (auto &paragraph : cell) {
                normalize(paragraph);
                paragraphs.append(&paragraph);
            }
            normalizeLists(paragraphs);
        }
    }
}

/// Gives \a content the only form that reading it back from a document would give.
void normalize(Content &content)
{
    Content result;
    for (auto &block : content) {
        if (auto *paragraph = std::get_if<Paragraph>(&block)) {
            normalize(*paragraph);
            result.append(block);
            continue;
        }
        auto &table = std::get<Table>(block);
        normalize(table);
        if (table.rows.isEmpty()) {
            continue;
        }
        if (result.isEmpty() || std::holds_alternative<Table>(result.constLast())) {
            result.append(Paragraph());
        }
        result.append(block);
    }
    if (result.isEmpty() || std::holds_alternative<Table>(result.constLast())) {
        result.append(Paragraph());
    }

    QList<Paragraph *> paragraphs;
    for (auto &block : result) {
        paragraphs.append(std::get_if<Paragraph>(&block));
    }
    normalizeLists(paragraphs);
    content = result;
}

/// Turns each row of a table into a paragraph, for places where a table can't go.
QList<Paragraph> withoutTables(const Content &content)
{
    QList<Paragraph> result;
    for (const auto &block : content) {
        if (const auto *paragraph = std::get_if<Paragraph>(&block)) {
            result.append(*paragraph);
            continue;
        }
        for (const auto &row : std::get<Table>(block).rows) {
            Paragraph line;
            for (qsizetype i = 0; i < row.size(); ++i) {
                if (i > 0) {
                    line.runs.append(Run{.text = QStringLiteral("\t")});
                }
                for (qsizetype j = 0; j < row.at(i).size(); ++j) {
                    if (j > 0) {
                        line.runs.append(Run{.text = QStringLiteral(" ")});
                    }
                    line.runs.append(row.at(i).at(j).runs);
                }
            }
            result.append(line);
        }
    }
    return result;
}

// --- Formats of a document ---

QTextBlockFormat blockFormat(const Paragraph &paragraph)
{
    QTextBlockFormat format;
    format.setProperty(kStyleProperty, static_cast<int>(paragraph.style));
    switch (paragraph.alignment) {
    case Alignment::Left:   break;
    case Alignment::Center: format.setAlignment(Qt::AlignHCenter); break;
    case Alignment::Right:  format.setAlignment(Qt::AlignRight); break;
    }
    return format;
}

/// The size is only here for empty paragraphs, whose height comes from it. Look sets the others.
QTextCharFormat sizeFormat(const Style style)
{
    QTextCharFormat format;
    format.setProperty(QTextFormat::FontPixelSize, pixelSize(style));
    return format;
}

QTextCharFormat charFormat(const Run &run, const Style style)
{
    QTextCharFormat format = sizeFormat(style);
    if (run.bold)      { format.setFontWeight(QFont::Bold); }
    if (run.italic)    { format.setFontItalic(true); }
    if (run.underline) { format.setFontUnderline(true); }
    if (run.script == Script::Sub)   { format.setVerticalAlignment(QTextCharFormat::AlignSubScript); }
    if (run.script == Script::Super) { format.setVerticalAlignment(QTextCharFormat::AlignSuperScript); }
    if (!run.color.isEmpty())        { format.setProperty(kColorProperty, run.color); }
    return format;
}

/// How words with \a format look, without any text.
Run runOf(const QTextCharFormat &format)
{
    Run run;
    run.color = format.stringProperty(kColorProperty);
    run.bold = format.fontWeight() >= QFont::DemiBold;
    run.italic = format.fontItalic();
    run.underline = format.fontUnderline();
    switch (format.verticalAlignment()) {
    case QTextCharFormat::AlignSubScript:   run.script = Script::Sub; break;
    case QTextCharFormat::AlignSuperScript: run.script = Script::Super; break;
    default: break;
    }
    return run;
}

Style styleOf(const QTextBlock &block)
{
    const QTextBlockFormat format = block.blockFormat();
    return format.hasProperty(kStyleProperty) ? static_cast<Style>(format.intProperty(kStyleProperty)) : Style::Normal;
}

Alignment alignmentOf(const QTextBlock &block)
{
    const auto alignment = block.blockFormat().alignment();
    if (alignment & Qt::AlignHCenter) { return Alignment::Center; }
    if (alignment & Qt::AlignRight)   { return Alignment::Right; }
    return Alignment::Left;
}

ListKind listOf(const QTextBlock &block)
{
    const auto *list = block.textList();
    if (!list) {
        return ListKind::None;
    }
    // The styles with numbers or letters come after the ones with bullets, and are negative
    return (list->format().style() <= QTextListFormat::ListDecimal) ? ListKind::Numbers : ListKind::Bullets;
}

QTextListFormat listFormat(const ListKind kind)
{
    QTextListFormat format;
    format.setStyle(kind == ListKind::Numbers ? QTextListFormat::ListDecimal : QTextListFormat::ListDisc);
    format.setIndent(1);
    return format;
}

QTextTableFormat tableFormat(const bool header, const bool lines)
{
    QTextTableFormat format;
    format.setBorderCollapse(true);
    format.setBorderStyle(QTextFrameFormat::BorderStyle_Solid);
    format.setBorderBrush(kTableLines);
    format.setBorder(lines ? 1 : 0);
    format.setCellSpacing(0);
    format.setCellPadding(0); // each cell has its own
    format.setTopMargin(kTableSpace);
    format.setBottomMargin(kTableSpace);
    format.setHeaderRowCount(header ? 1 : 0);
    return format;
}

/// Gives every cell its margins, and the first row its background if it is a heading.
void decorate(QTextTable &table)
{
    const bool header = table.format().headerRowCount() > 0;
    for (int row = 0; row < table.rows(); ++row) {
        for (int column = 0; column < table.columns(); ++column) {
            QTextTableCell cell = table.cellAt(row, column);
            const QTextCharFormat before = cell.format();
            QTextTableCellFormat after = before.toTableCellFormat();
            after.setLeftPadding(kCellMargins.left());
            after.setRightPadding(kCellMargins.right());
            after.setTopPadding(kCellMargins.top());
            after.setBottomPadding(kCellMargins.bottom());
            if (header && row == 0) {
                after.setBackground(kTableHeader);
            } else {
                after.clearBackground();
            }
            if (after != before) {
                cell.setFormat(after);
            }
        }
    }
}

// --- Reading a document ---

/// The part of a document that a function works on: this app's own, or one from another program.
enum class Source { Own, Foreign };

/// Reads the part of \a block between the positions \a start and \a end.
Paragraph readParagraph(const QTextBlock &block, const Source source, const int start = 0, const int end = INT_MAX)
{
    Paragraph paragraph;
    paragraph.style = styleOf(block);
    paragraph.alignment = alignmentOf(block);
    paragraph.list = listOf(block);
    paragraph.startsList = block.textList() && (block.textList()->itemNumber(block) == 0);
    if (source == Source::Foreign && block.blockFormat().headingLevel() > 0) {
        paragraph.style = (block.blockFormat().headingLevel() == 1) ? Style::Title : Style::Heading;
    }

    for (auto it = block.begin(); !it.atEnd(); ++it) {
        const auto fragment = it.fragment();
        const int first = (std::max)(start - fragment.position(), 0);
        const int last = (std::min)(end - fragment.position(), fragment.length());
        if (first >= last) {
            continue;
        }
        const QTextCharFormat format = fragment.charFormat();
        Run run = runOf(format);
        run.text = fragment.text().mid(first, last - first);
        if (source == Source::Foreign) {
            run.bold &= !isBold(paragraph.style);
            run.underline &= !format.isAnchor();
            run.text.replace(QChar::Nbsp, QLatin1Char(' ')); // other programs use them for spacing
        }
        paragraph.runs.append(run);
    }
    return paragraph;
}

void readBlocks(QTextFrame::iterator it, const Source source, Content &content);

Table readTable(const QTextTable &table, const Source source)
{
    Table result;
    result.header = table.format().headerRowCount() > 0;
    result.lines = (table.format().border() > 0) || (source == Source::Foreign);
    for (int row = 0; row < table.rows(); ++row) {
        QList<Table::Cell> cells;
        for (int column = 0; column < table.columns(); ++column) {
            const QTextTableCell cell = table.cellAt(row, column);
            Content content;
            // A cell that covers several places is given again in each of them
            if (cell.row() == row && cell.column() == column) {
                readBlocks(cell.begin(), source, content);
            }
            cells.append(withoutTables(content));
        }
        result.rows.append(cells);
    }

    if (source == Source::Foreign && !result.header && result.rows.size() > 1) {
        // Few programs say which rows are headings, but they show them in bold
        const auto &first = result.rows.constFirst();
        result.header = std::all_of(first.cbegin(), first.cend(), [](const Table::Cell &cell) {
            return std::all_of(cell.cbegin(), cell.cend(), [](const Paragraph &paragraph) {
                return !paragraph.runs.isEmpty()
                       && std::all_of(paragraph.runs.cbegin(), paragraph.runs.cend(), [](const Run &run) { return run.bold; });
            });
        });
    }
    return result;
}

void readBlocks(QTextFrame::iterator it, const Source source, Content &content)
{
    for (; !it.atEnd(); ++it) {
        if (auto *frame = it.currentFrame()) {
            const auto *table = qobject_cast<QTextTable *>(frame);
            // Other programs also use tables, with a single cell, to place things on a page
            if (table && (source == Source::Own || table->rows() * table->columns() > 1)) {
                // In two steps, because GCC warns about an uninitialized paragraph where a block with a table is moved
                content.append(Block());
                content.last() = readTable(*table, source);
            } else {
                readBlocks(frame->begin(), source, content);
            }
        } else if (it.currentBlock().isValid()) {
            content.append(readParagraph(it.currentBlock(), source));
        }
    }
}

Content read(const QTextDocument &document, const Source source)
{
    Content content;
    readBlocks(document.rootFrame()->begin(), source, content);
    normalize(content);
    return content;
}

// --- Writing to a document ---

/// Writes paragraphs and tables one after the other, from the cursor on.
class Writer
{
public:
    /// \a fresh is \c true if the first paragraph takes the empty one with the cursor.
    Writer(QTextCursor &cursor, const bool fresh)
        : m_cursor(cursor)
        , m_fresh(fresh)
    {
    }

    /// Lets the next list items go on with the list that the cursor is in.
    void continueList()
    {
        const QTextBlock block = m_cursor.block();
        m_numbers = (listOf(block) == ListKind::Numbers) ? block.textList() : nullptr;
        m_bullets = (listOf(block) == ListKind::Bullets) ? block.textList() : nullptr;
    }

    void words(const Paragraph &paragraph, const Style style)
    {
        for (const auto &run : paragraph.runs) {
            m_cursor.insertText(run.text, charFormat(run, style));
        }
        m_fresh = false;
    }

    void paragraph(const Paragraph &paragraph)
    {
        if (m_fresh) {
            m_cursor.setBlockFormat(blockFormat(paragraph));
            // Merged, because in a table this format is also the one of the cell
            m_cursor.mergeBlockCharFormat(sizeFormat(paragraph.style));
        } else {
            m_cursor.insertBlock(blockFormat(paragraph), sizeFormat(paragraph.style));
        }

        if (paragraph.list == ListKind::Numbers) {
            addTo(m_numbers, paragraph);
        } else if (paragraph.list == ListKind::Bullets) {
            addTo(m_bullets, paragraph);
        }
        words(paragraph, paragraph.style);
    }

    void table(const Table &table)
    {
        const auto rows = static_cast<int>(table.rows.size());
        const auto columns = static_cast<int>(table.rows.constFirst().size());
        QTextTable *written = m_cursor.insertTable(rows, columns, tableFormat(table.header, table.lines));
        for (int row = 0; row < rows; ++row) {
            for (int column = 0; column < columns; ++column) {
                QTextCursor cursor = written->cellAt(row, column).firstCursorPosition();
                Writer writer(cursor, true);
                for (const auto &paragraph : table.rows.at(row).at(column)) {
                    writer.paragraph(paragraph);
                }
            }
        }
        decorate(*written);
        m_cursor.setPosition(written->lastPosition() + 1);
        m_fresh = true;
    }

private:
    void addTo(QTextList *&list, const Paragraph &paragraph)
    {
        if (list && !paragraph.startsList) {
            list->add(m_cursor.block());
        } else {
            list = m_cursor.createList(listFormat(paragraph.list));
        }
    }

    QTextCursor &m_cursor;
    QTextList *m_numbers = nullptr;
    QTextList *m_bullets = nullptr;
    bool m_fresh;
};

// --- Editing ---

/// The table cell with \a block, or -1: paragraphs with the same value can be in one list.
int containerOf(const QTextBlock &block)
{
    QTextCursor cursor(block);
    const auto *table = cursor.currentTable();
    return table ? table->cellAt(cursor).firstPosition() : -1;
}

QList<QTextTableCell> selectedCells(const QTextCursor &cursor)
{
    QList<QTextTableCell> cells;
    const auto *table = cursor.currentTable();
    int row = -1;
    int rows = 0;
    int column = -1;
    int columns = 0;
    cursor.selectedTableCells(&row, &rows, &column, &columns);
    if (table && row < 0) {
        cells.append(table->cellAt(cursor));
    } else if (table) {
        for (int r = row; r < row + rows; ++r) {
            for (int c = column; c < column + columns; ++c) {
                cells.append(table->cellAt(r, c));
            }
        }
    }
    return cells;
}

QList<QTextBlock> selectedBlocks(const QTextCursor &cursor)
{
    QList<QTextBlock> blocks;
    if (cursor.hasComplexSelection()) {
        const auto cells = selectedCells(cursor);
        for (const auto &cell : cells) {
            for (auto it = cell.begin(); !it.atEnd(); ++it) {
                if (it.currentBlock().isValid()) {
                    blocks.append(it.currentBlock());
                }
            }
        }
        return blocks;
    }

    const int end = cursor.selectionEnd();
    for (auto block = cursor.document()->findBlock(cursor.selectionStart()); block.isValid(); block = block.next()) {
        // A selection that ends where a paragraph starts doesn't include it
        if (block.position() > end || (block.position() == end && !blocks.isEmpty())) {
            break;
        }
        blocks.append(block);
    }
    return blocks;
}

/// How the selected words look or, without a selection, the next ones to be typed.
QList<Run> selectedLooks(const QTextCursor &cursor)
{
    QList<Run> looks;
    if (cursor.hasSelection()) {
        const auto blocks = selectedBlocks(cursor);
        for (const auto &block : blocks) {
            for (auto it = block.begin(); !it.atEnd(); ++it) {
                const auto fragment = it.fragment();
                const bool selected = cursor.hasComplexSelection()
                                      || (fragment.position() < cursor.selectionEnd()
                                          && fragment.position() + fragment.length() > cursor.selectionStart());
                if (selected) {
                    looks.append(runOf(fragment.charFormat()));
                }
            }
        }
    }
    if (looks.isEmpty()) {
        looks.append(runOf(cursor.charFormat()));
    }
    return looks;
}

void leaveList(const QTextBlock &block)
{
    QTextBlockFormat format = block.blockFormat();
    format.setObjectIndex(-1);
    format.setIndent(0);
    QTextCursor(block).setBlockFormat(format);
}

/// To be called before a table goes where \a cursor is. What stays above it can be empty, and then
/// it isn't shown: it must not be a list item either, because that would count in the numbers.
void splitForTable(QTextCursor &cursor)
{
    if (cursor.atBlockStart()) {
        cursor.setBlockFormat(blockFormat(Paragraph()));
    }
}

/// The space above \a block: only a heading has it, to set its part of the text apart.
qreal spaceAbove(const QTextBlock &block)
{
    const QTextBlock above = block.previous();
    if (!isBold(styleOf(block)) || !above.isValid()) {
        return 0;
    }
    if (containerOf(above) == containerOf(block)) {
        return (styleOf(above) == styleOf(block)) ? 0 : kHeadingSpace;
    }
    const bool isFirstInCell = containerOf(block) >= 0;
    return isFirstInCell ? 0 : kHeadingSpace - kTableSpace;
}

/// Runs \a edit on the table with the cursor, as one undo step.
template<typename Function>
void editTable(QTextCursor &cursor, const Function &edit)
{
    if (auto *table = cursor.currentTable()) {
        cursor.beginEditBlock();
        edit(*table);
        cursor.endEditBlock();
        settle(*cursor.document());
    }
}

/// First and last selected row or column.
struct Range {
    int first;
    int last;
    int count() const { return last - first + 1; }
};

std::pair<Range, Range> selectedRowsAndColumns(const QTextCursor &cursor)
{
    const auto cells = selectedCells(cursor);
    const auto &first = cells.constFirst();
    const auto &last = cells.constLast();
    return {{first.row(), last.row()}, {first.column(), last.column()}};
}

} // namespace

// --- Styles ---

int pixelSize(const Style style)
{
    switch (style) {
    case Style::Title:   return 32;
    case Style::Heading: return 21;
    case Style::Normal:  return 15;
    case Style::Small:   return 12;
    }
    return 15;
}

bool isBold(const Style style)
{
    return style == Style::Title || style == Style::Heading;
}

// --- Conversions ---

Content fromPlainText(const QString &text, const Style style)
{
    QString lines = text;
    lines.replace(QLatin1String("\r\n"), QLatin1String("\n"));
    lines.replace(QLatin1Char('\r'), QLatin1Char('\n'));
    lines.replace(QChar::ParagraphSeparator, QLatin1Char('\n'));

    Content content;
    const auto split = lines.split(QLatin1Char('\n'));
    for (const auto &line : split) {
        Paragraph paragraph;
        paragraph.style = style;
        paragraph.runs.append(Run{.text = line});
        content.append(paragraph);
    }
    normalize(content);
    return content;
}

QString toPlainText(const Content &content)
{
    const auto words = [](const Paragraph &paragraph) {
        QString text;
        for (const auto &run : paragraph.runs) {
            text += run.text;
        }
        return text.replace(QChar::LineSeparator, QLatin1Char('\n'));
    };

    QStringList lines;
    int number = 0;
    for (qsizetype i = 0; i < content.size(); ++i) {
        if (const auto *table = std::get_if<Table>(&content.at(i))) {
            for (const auto &row : table->rows) {
                QStringList cells;
                for (const auto &cell : row) {
                    QStringList paragraphs;
                    std::transform(cell.cbegin(), cell.cend(), std::back_inserter(paragraphs), words);
                    cells.append(paragraphs.join(QLatin1Char(' ')).replace(QLatin1Char('\n'), QLatin1Char(' ')));
                }
                lines.append(cells.join(QLatin1Char('\t')));
            }
            continue;
        }

        const auto isTable = [&content](const qsizetype index) {
            return index >= 0 && index < content.size() && std::holds_alternative<Table>(content.at(index));
        };
        if (isEmptyParagraph(content.at(i)) && (isTable(i - 1) || isTable(i + 1))) {
            continue; // not shown
        }

        const auto &paragraph = std::get<Paragraph>(content.at(i));
        switch (paragraph.list) {
        case ListKind::None:
            lines.append(words(paragraph));
            break;
        case ListKind::Bullets:
            lines.append(QStringLiteral("\u2022 ") + words(paragraph));
            break;
        case ListKind::Numbers:
            number = paragraph.startsList ? 1 : number + 1;
            lines.append(QStringLiteral("%1. ").arg(number) + words(paragraph));
            break;
        }
    }
    return lines.join(QLatin1Char('\n'));
}

bool isPlain(const Content &content)
{
    const auto *first = std::get_if<Paragraph>(&content.constFirst());
    return first && std::all_of(content.cbegin(), content.cend(), [first](const Block &block) {
        const auto *paragraph = std::get_if<Paragraph>(&block);
        if (!paragraph) {
            return false;
        }
        Paragraph plain;
        plain.style = first->style;
        if (!paragraph->runs.isEmpty()) {
            plain.runs.append(Run{.text = paragraph->runs.constFirst().text});
        }
        return *paragraph == plain && (plain.runs.isEmpty() || !plain.runs.constFirst().text.contains(QChar::LineSeparator));
    });
}

std::optional<Content> fromHtml(const QString &html)
{
    /// XML doesn't know this name, which is common in HTML.
    class Entities : public QXmlStreamEntityResolver
    {
        QString resolveUndeclaredEntity(const QString &name) override
        {
            return (name == QLatin1String("nbsp")) ? QString(QChar(QChar::Nbsp)) : QString();
        }
    };

    static const QRegularExpression lineBreak(QStringLiteral("\\s*\\n\\s*"));

    Entities entities;
    QXmlStreamReader xml(QLatin1String("<html>") + html + QLatin1String("</html>"));
    xml.setEntityResolver(&entities);

    Content content;
    std::optional<Table> table;
    int tableDepth = 0; // a table inside another only gives its words
    int cellDepth = 0;

    std::optional<Paragraph> open;
    bool openByTag = false; // not just by loose words
    QList<Run> looks{Run()}; // of the open tags
    QList<Paragraph> lists;  // what the open lists give to their items
    bool hasNumbers = false;

    const auto close = [&] {
        if (open && (openByTag || !open->runs.isEmpty())) {
            if (cellDepth > 0) {
                table->rows.last().last().append(*open);
            } else if (!table) {
                content.append(*open);
            }
        }
        open.reset();
        openByTag = false;
    };
    const auto openWith = [&](Paragraph paragraph) {
        close();
        const auto align = xml.attributes().value(QLatin1String("align"));
        if (align.compare(QLatin1String("center"), Qt::CaseInsensitive) == 0) {
            paragraph.alignment = Alignment::Center;
        } else if (align.compare(QLatin1String("right"), Qt::CaseInsensitive) == 0) {
            paragraph.alignment = Alignment::Right;
        }
        open = paragraph;
        openByTag = true;
    };
    const auto addWords = [&](const QString &text) {
        if (table && cellDepth == 0) {
            return;
        }
        if (!open) {
            open.emplace();
        }
        Run run = looks.constLast();
        run.text = text;
        open->runs.append(run);
    };

    while (!xml.atEnd()) {
        const auto token = xml.readNext();
        if (token == QXmlStreamReader::DTD) {
            return std::nullopt; // it could define entities that grow without limit
        }

        if (token == QXmlStreamReader::Characters) {
            QString text = xml.text().toString();
            if (text.contains(QLatin1Char('\n'))) {
                if (!openByTag && text.trimmed().isEmpty()) {
                    continue; // only there to make the source easier to read
                }
                text.replace(lineBreak, QStringLiteral(" "));
            }
            addWords(text);
            continue;
        }

        if (token == QXmlStreamReader::StartElement) {
            const QString tag = xml.name().toString().toLower();
            const QString className = xml.attributes().value(QLatin1String("class")).toString();
            Run look = looks.constLast();

            if (tag == QLatin1String("h1")) {
                openWith(Paragraph{.style = Style::Title});
            } else if (tag == QLatin1String("h2")) {
                openWith(Paragraph{.style = Style::Heading});
            } else if (tag == QLatin1String("p")) {
                openWith(Paragraph{.style = styleOfClass(className)});
            } else if (tag == QLatin1String("ul")) {
                lists.append(Paragraph{.list = ListKind::Bullets, .startsList = true});
            } else if (tag == QLatin1String("ol")) {
                const bool goesOn = hasNumbers && xml.attributes().value(QLatin1String("start")).toInt() > 1;
                lists.append(Paragraph{.list = ListKind::Numbers, .startsList = !goesOn});
                hasNumbers = true;
            } else if (tag == QLatin1String("li")) {
                Paragraph item = lists.isEmpty() ? Paragraph{.list = ListKind::Bullets} : lists.constLast();
                item.style = styleOfClass(className);
                openWith(item);
                if (!lists.isEmpty()) {
                    lists.last().startsList = false;
                }
            } else if (tag == QLatin1String("table")) {
                if (++tableDepth == 1) {
                    close();
                    table.emplace();
                    table->lines = xml.attributes().value(QLatin1String("border")).toInt() > 0;
                }
            } else if (tableDepth == 1 && cellDepth == 0 && tag == QLatin1String("tr")) {
                table->rows.append(QList<Table::Cell>());
            } else if (tableDepth == 1 && (tag == QLatin1String("td") || tag == QLatin1String("th")) && ++cellDepth == 1) {
                if (table->rows.isEmpty()) {
                    table->rows.append(QList<Table::Cell>());
                }
                table->header |= (tag == QLatin1String("th")) && table->rows.size() == 1;
                table->rows.last().append(Table::Cell());
            } else if (tag == QLatin1String("br")) {
                addWords(QString(QChar(QChar::LineSeparator)));
            } else if (tag == QLatin1String("b") || tag == QLatin1String("strong")) {
                look.bold = true;
            } else if (tag == QLatin1String("i") || tag == QLatin1String("em")) {
                look.italic = true;
            } else if (tag == QLatin1String("u")) {
                look.underline = true;
            } else if (tag == QLatin1String("sub")) {
                look.script = Script::Sub;
            } else if (tag == QLatin1String("sup")) {
                look.script = Script::Super;
            } else if (tag == QLatin1String("span") && !className.isEmpty()) {
                look.color = knownColor(className);
            }
            looks.append(look);
            continue;
        }

        if (token == QXmlStreamReader::EndElement) {
            const QString tag = xml.name().toString().toLower();
            looks.removeLast();

            if (tag == QLatin1String("h1") || tag == QLatin1String("h2") || tag == QLatin1String("p") || tag == QLatin1String("li")) {
                close();
            } else if (tag == QLatin1String("ul") || tag == QLatin1String("ol")) {
                close();
                lists.removeLast();
            } else if (tableDepth == 1 && (tag == QLatin1String("td") || tag == QLatin1String("th"))) {
                close();
                --cellDepth;
            } else if (tag == QLatin1String("table") && --tableDepth == 0) {
                close();
                content.append(*std::exchange(table, std::nullopt));
            }
        }
    }
    if (xml.hasError()) {
        return std::nullopt;
    }

    close();
    normalize(content);
    return content;
}

QString toHtml(const Content &content)
{
    const auto words = [](const Paragraph &paragraph) {
        QString html;
        for (const auto &run : paragraph.runs) {
            QStringList tags;
            if (run.bold)                    { tags.append(QStringLiteral("b")); }
            if (run.italic)                  { tags.append(QStringLiteral("i")); }
            if (run.underline)               { tags.append(QStringLiteral("u")); }
            if (run.script == Script::Sub)   { tags.append(QStringLiteral("sub")); }
            if (run.script == Script::Super) { tags.append(QStringLiteral("sup")); }

            QString text = run.text.toHtmlEscaped().replace(QChar::LineSeparator, QLatin1String("<br/>"));
            for (const auto &tag : std::as_const(tags)) {
                text = QStringLiteral("<%1>").arg(tag) + text + QStringLiteral("</%1>").arg(tag);
            }
            if (!run.color.isEmpty()) {
                text = QStringLiteral("<span class=\"%1\">").arg(run.color.toLower()) + text + QStringLiteral("</span>");
            }
            html += text;
        }
        return html;
    };

    const auto element = [&words](const QString &tag, const QString &className, const Paragraph &paragraph) {
        QString html = QLatin1Char('<') + tag;
        if (!className.isEmpty()) {
            html += QStringLiteral(" class=\"%1\"").arg(className);
        }
        if (paragraph.alignment != Alignment::Left) {
            html += (paragraph.alignment == Alignment::Center) ? QStringLiteral(" align=\"center\"") : QStringLiteral(" align=\"right\"");
        }
        return html + QLatin1Char('>') + words(paragraph) + QStringLiteral("</%1>").arg(tag);
    };

    /// Writes paragraphs that follow each other, with the tags of their lists.
    class Paragraphs
    {
    public:
        explicit Paragraphs(QString &html) : m_html(html) {}

        void add(const Paragraph &paragraph, const decltype(element) &write)
        {
            if (paragraph.list != m_list || paragraph.startsList) {
                endList();
            }
            if (paragraph.list == ListKind::Numbers) {
                m_number = paragraph.startsList ? 1 : m_number + 1;
            }
            if (m_list == ListKind::None && paragraph.list != ListKind::None) {
                m_list = paragraph.list;
                if (m_list == ListKind::Bullets) {
                    m_html += QLatin1String("<ul>");
                } else {
                    m_html += (m_number > 1) ? QStringLiteral("<ol start=\"%1\">").arg(m_number) : QStringLiteral("<ol>");
                }
            }

            if (paragraph.list != ListKind::None) {
                m_html += write(QStringLiteral("li"), styleClass(paragraph.style), paragraph);
            } else if (isBold(paragraph.style)) {
                m_html += write(paragraph.style == Style::Title ? QStringLiteral("h1") : QStringLiteral("h2"), {}, paragraph);
            } else {
                m_html += write(QStringLiteral("p"), styleClass(paragraph.style), paragraph);
            }
        }

        void endList()
        {
            if (m_list != ListKind::None) {
                m_html += (m_list == ListKind::Bullets) ? QLatin1String("</ul>") : QLatin1String("</ol>");
                m_list = ListKind::None;
            }
        }

    private:
        QString &m_html;
        ListKind m_list = ListKind::None;
        int m_number = 0;
    };

    QString html;
    Paragraphs paragraphs(html);
    for (const auto &block : content) {
        if (const auto *paragraph = std::get_if<Paragraph>(&block)) {
            paragraphs.add(*paragraph, element);
            continue;
        }

        paragraphs.endList();
        const auto &table = std::get<Table>(block);
        html += table.lines ? QLatin1String("<table border=\"1\">") : QLatin1String("<table>");
        for (qsizetype row = 0; row < table.rows.size(); ++row) {
            const auto tag = (table.header && row == 0) ? QLatin1String("th>") : QLatin1String("td>");
            html += QLatin1String("<tr>");
            for (const auto &cell : table.rows.at(row)) {
                html += QLatin1Char('<') + tag;
                Paragraph plain;
                plain.runs = cell.constFirst().runs;
                if (cell.size() == 1 && cell.constFirst() == plain) {
                    html += words(plain);
                } else {
                    Paragraphs inCell(html);
                    for (const auto &paragraph : cell) {
                        inCell.add(paragraph, element);
                    }
                    inCell.endList();
                }
                html += QLatin1String("</") + tag;
            }
            html += QLatin1String("</tr>");
        }
        html += QLatin1String("</table>");
    }
    paragraphs.endList();
    return html;
}

Content fromPastedHtml(const QString &html)
{
    /// Never loads the images and style sheets that \a html mentions.
    class ClosedDocument : public QTextDocument
    {
        QVariant loadResource(int, const QUrl &) override { return {}; }
    };

    ClosedDocument document;
    document.setHtml(html);
    return read(document, Source::Foreign);
}

Content fromDocument(const QTextDocument &document)
{
    return read(document, Source::Own);
}

Content fromSelection(const QTextCursor &cursor)
{
    // Not with QTextDocumentFragment, which loses the style and the list of the first paragraph
    Content content;
    if (cursor.hasComplexSelection()) {
        const Table all = readTable(*cursor.currentTable(), Source::Own);
        const auto [rows, columns] = selectedRowsAndColumns(cursor);
        Table table;
        table.header = all.header && rows.first == 0;
        table.lines = all.lines;
        for (int row = rows.first; row <= rows.last; ++row) {
            table.rows.append(all.rows.at(row).mid(columns.first, columns.count()));
        }
        content.append(table);
        normalize(content);
        return content;
    }

    const auto tableAt = [&cursor](const int position) {
        QTextCursor place(cursor.document());
        place.setPosition(position);
        return place.currentTable();
    };
    const int start = cursor.selectionStart();
    const int end = cursor.selectionEnd();
    const auto *around = (tableAt(start) == tableAt(end)) ? tableAt(start) : nullptr; // the selection is in one of its cells

    QList<const QTextList *> lists;
    auto block = cursor.document()->findBlock(start);
    while (block.isValid() && block.position() <= end) {
        if (const auto *table = tableAt(block.position()); table && table != around) {
            content.append(readTable(*table, Source::Own));
            block = cursor.document()->findBlock(table->lastPosition() + 1);
            continue;
        }
        Paragraph paragraph = readParagraph(block, Source::Own, start, end);
        if (const auto *list = block.textList()) {
            paragraph.startsList = !lists.contains(list); // the items above may not be selected
            lists.append(list);
        }
        content.append(paragraph);
        block = block.next();
    }
    normalize(content);
    return content;
}

void toDocument(const Content &content, QTextDocument &document)
{
    Content normalized = content;
    normalize(normalized);

    document.setUndoRedoEnabled(false);
    document.clear();
    QTextCursor cursor(&document);
    cursor.beginEditBlock();
    Writer writer(cursor, true);
    for (const auto &block : std::as_const(normalized)) {
        if (const auto *paragraph = std::get_if<Paragraph>(&block)) {
            writer.paragraph(*paragraph);
        } else {
            writer.table(std::get<Table>(block));
        }
    }
    cursor.endEditBlock();
    settle(document);
    document.setUndoRedoEnabled(true);
}

void settle(QTextDocument &document)
{
    QTextCursor cursor(&document);
    bool changed = false;
    const auto beforeChange = [&] {
        if (!changed) {
            cursor.joinPreviousEditBlock();
            changed = true;
        }
    };

    QMap<int, QTextList *> lists; // the last one in each cell
    for (auto block = document.begin(); block.isValid(); block = block.next()) {
        if (const qreal space = spaceAbove(block); block.blockFormat().topMargin() != space) {
            beforeChange();
            QTextBlockFormat format;
            format.setTopMargin(space);
            QTextCursor(block).mergeBlockFormat(format);
        }

        if (listOf(block) == ListKind::Numbers) {
            // Qt numbers an item by the list it belongs to, wherever it is, so a list put in the
            // middle of another would leave the items below with the numbers they had
            auto *&last = lists[containerOf(block)];
            if (last && last != block.textList() && block.textList()->itemNumber(block) != 0) {
                beforeChange();
                last->add(block);
            }
            last = block.textList();
        }
    }
    if (changed) {
        cursor.endEditBlock();
    }
}

Style mainStyle(const Content &content)
{
    std::array<qsizetype, 4> sizes{};
    std::optional<Style> first;
    Content copy = content;
    eachParagraph(copy, [&](const Paragraph &paragraph) {
        first = first.value_or(paragraph.style);
        for (const auto &run : paragraph.runs) {
            sizes.at(static_cast<size_t>(paragraph.style)) += run.text.size();
        }
    });
    const auto most = std::max_element(sizes.cbegin(), sizes.cend());
    return (*most == 0) ? first.value_or(Style::Normal) : static_cast<Style>(std::distance(sizes.cbegin(), most));
}

void changeStyles(Content &content, const std::function<Style(Style)> &change)
{
    eachParagraph(content, [&change](Paragraph &paragraph) { paragraph.style = change(paragraph.style); });
}

// --- Editing ---

State stateAt(const QTextCursor &cursor)
{
    const auto blocks = selectedBlocks(cursor);
    const auto looks = selectedLooks(cursor);
    const auto &block = blocks.constFirst();
    const auto &look = looks.constFirst();
    const auto allBlocks = [&blocks](const auto &test) { return std::all_of(blocks.cbegin(), blocks.cend(), test); };
    const auto allLooks = [&looks](const auto &test) { return std::all_of(looks.cbegin(), looks.cend(), test); };

    State state;
    if (allBlocks([&](const QTextBlock &other) { return styleOf(other) == styleOf(block); })) {
        state.style = styleOf(block);
    }
    if (allBlocks([&](const QTextBlock &other) { return alignmentOf(other) == alignmentOf(block); })) {
        state.alignment = alignmentOf(block);
    }
    if (allBlocks([&](const QTextBlock &other) { return listOf(other) == listOf(block); })) {
        state.list = listOf(block);
    }
    if (allLooks([&](const Run &other) { return other.color == look.color; })) {
        state.color = look.color;
    }
    if (allLooks([&](const Run &other) { return other.script == look.script; })) {
        state.script = look.script;
    }
    state.alwaysBold = allBlocks([](const QTextBlock &other) { return isBold(styleOf(other)); });
    state.bold = state.alwaysBold || allLooks([](const Run &other) { return other.bold; });
    state.italic = allLooks([](const Run &other) { return other.italic; });
    state.underline = allLooks([](const Run &other) { return other.underline; });
    if (const auto *table = cursor.currentTable()) {
        state.inTable = true;
        state.tableHeader = table->format().headerRowCount() > 0;
        state.tableLines = table->format().border() > 0;
    }
    return state;
}

QRectF barBesideTable(const QTextCursor &cursor)
{
    if (cursor.block().length() > 1 || cursor.currentTable()) {
        return {};
    }
    const auto *layout = cursor.document()->documentLayout();
    const auto frames = cursor.document()->rootFrame()->childFrames();
    for (auto *frame : frames) {
        const auto *table = qobject_cast<QTextTable *>(frame);
        const bool isAbove = table && cursor.position() == table->firstPosition() - 1;
        if (!table || (!isAbove && cursor.position() != table->lastPosition() + 1)) {
            continue;
        }
        // The position that Qt gives for a table isn't its corner, but the size is right
        const QPointF firstWord = layout->blockBoundingRect(table->cellAt(0, 0).firstCursorPosition().block()).topLeft();
        const QSizeF size = layout->frameBoundingRect(frame).size();
        const qreal border = table->format().border();
        const qreal left = firstWord.x() - kCellMargins.left() - border;
        const qreal top = firstWord.y() - kCellMargins.top() - border;
        const qreal bottom = top + size.height() - (2 * kTableSpace);
        return QRectF(left, isAbove ? top - 4 : bottom + 2, size.width(), 2);
    }
    return {};
}

void setBold(QTextCursor &cursor, const bool bold)
{
    QTextCharFormat format;
    format.setFontWeight(bold ? QFont::Bold : QFont::Normal);
    cursor.mergeCharFormat(format);
}

void setItalic(QTextCursor &cursor, const bool italic)
{
    QTextCharFormat format;
    format.setFontItalic(italic);
    cursor.mergeCharFormat(format);
}

void setUnderline(QTextCursor &cursor, const bool underline)
{
    QTextCharFormat format;
    format.setFontUnderline(underline);
    cursor.mergeCharFormat(format);
}

void setScript(QTextCursor &cursor, const Script script)
{
    QTextCharFormat format;
    format.setVerticalAlignment(script == Script::Sub     ? QTextCharFormat::AlignSubScript
                                : script == Script::Super ? QTextCharFormat::AlignSuperScript
                                                          : QTextCharFormat::AlignNormal);
    cursor.mergeCharFormat(format);
}

void setColor(QTextCursor &cursor, const QString &color)
{
    QTextCharFormat format;
    format.setProperty(kColorProperty, knownColor(color));
    cursor.mergeCharFormat(format);
}

void setStyle(QTextCursor &cursor, const Style style)
{
    QTextBlockFormat format;
    format.setProperty(kStyleProperty, static_cast<int>(style));

    cursor.beginEditBlock();
    const auto blocks = selectedBlocks(cursor);
    for (const auto &block : blocks) {
        QTextCursor change(block);
        change.mergeBlockFormat(format);
        change.mergeBlockCharFormat(sizeFormat(style));
    }
    cursor.endEditBlock();
    settle(*cursor.document());
}

void setAlignment(QTextCursor &cursor, const Alignment alignment)
{
    Paragraph paragraph;
    paragraph.alignment = alignment;
    QTextBlockFormat format;
    format.setAlignment(blockFormat(paragraph).alignment()); // set even if it is the default, to replace another

    cursor.beginEditBlock();
    const auto blocks = selectedBlocks(cursor);
    for (const auto &block : blocks) {
        QTextCursor(block).mergeBlockFormat(format);
    }
    cursor.endEditBlock();
}

void setList(QTextCursor &cursor, const ListKind kind)
{
    // A list of this kind that touches \a block, to be continued by it
    const auto listIn = [kind](const QTextBlock &neighbor, const QTextBlock &block) -> QTextList * {
        const bool same = neighbor.isValid() && listOf(neighbor) == kind && containerOf(neighbor) == containerOf(block);
        return same ? neighbor.textList() : nullptr;
    };

    cursor.beginEditBlock();
    const auto blocks = selectedBlocks(cursor);
    for (const auto &block : blocks) {
        if (listOf(block) == kind) {
            continue;
        }
        leaveList(block);
        if (kind == ListKind::None) {
            continue;
        }
        if (auto *above = listIn(block.previous(), block)) {
            above->add(block);
        } else {
            QTextCursor(block).createList(listFormat(kind));
        }
        // The items right below go on with the numbers
        for (auto next = block.next(); listIn(next, block) && next.textList() != block.textList(); next = next.next()) {
            block.textList()->add(next);
        }
    }
    cursor.endEditBlock();
    settle(*cursor.document());
}

void insert(QTextCursor &cursor, Content content)
{
    if (cursor.currentTable()) {
        const auto paragraphs = withoutTables(content);
        content = Content(paragraphs.cbegin(), paragraphs.cend());
    }
    normalize(content);

    cursor.beginEditBlock();
    cursor.removeSelectedText();
    const bool empty = cursor.block().text().isEmpty();
    const QTextBlockFormat format = cursor.blockFormat();
    if (!empty && content.size() > 1 && std::holds_alternative<Table>(content.at(1))) {
        splitForTable(cursor);
    }
    Writer writer(cursor, true);
    for (qsizetype i = 0; i < content.size(); ++i) {
        const auto *paragraph = std::get_if<Paragraph>(&content.at(i));
        if (!paragraph) {
            writer.table(std::get<Table>(content.at(i)));
        } else if (i == 0 && (!empty || content.size() == 1)) {
            writer.continueList();
            writer.words(*paragraph, styleOf(cursor.block()));
        } else if (paragraph->runs.isEmpty() && i > 0 && i == content.size() - 1 && std::holds_alternative<Table>(content.at(i - 1))) {
            if (!cursor.atBlockEnd()) {
                cursor.setBlockFormat(format);
            }
            break; // what was after the cursor is already there
        } else {
            writer.paragraph(*paragraph);
        }
    }
    cursor.endEditBlock();
    settle(*cursor.document());
}

void insertParagraph(QTextCursor &cursor)
{
    cursor.beginEditBlock();
    cursor.removeSelectedText();
    const QTextBlock block = cursor.block();
    if (block.textList() && block.text().isEmpty()) {
        leaveList(block);
    } else {
        QTextBlockFormat format = block.blockFormat();
        Style style = styleOf(block);
        Run look = runOf(cursor.charFormat());
        if (isBold(style) && cursor.atBlockEnd()) {
            style = Style::Normal;
            look = Run();
            format.setProperty(kStyleProperty, static_cast<int>(style));
        }
        cursor.insertBlock(format, charFormat(look, style));
    }
    cursor.endEditBlock();
    settle(*cursor.document());
}

bool leaveListAtStart(QTextCursor &cursor)
{
    if (cursor.hasSelection() || !cursor.atBlockStart() || !cursor.block().textList()) {
        return false;
    }
    cursor.beginEditBlock();
    leaveList(cursor.block());
    cursor.endEditBlock();
    settle(*cursor.document());
    return true;
}

void insertTable(QTextCursor &cursor, const int rows, const int columns)
{
    if (cursor.currentTable()) {
        return;
    }
    cursor.clearSelection();
    cursor.beginEditBlock();
    const QTextBlockFormat format = cursor.blockFormat();
    splitForTable(cursor);
    QTextTable *table = cursor.insertTable(rows, columns, tableFormat(true, true));
    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            QTextCursor cell = table->cellAt(row, column).firstCursorPosition();
            Writer(cell, true).paragraph(Paragraph());
        }
    }
    decorate(*table);

    // The rest of a paragraph goes on as it was, but a new one is a normal one
    QTextCursor below(cursor.document());
    below.setPosition(table->lastPosition() + 1);
    if (below.atBlockEnd()) {
        Writer(below, true).paragraph(Paragraph());
    } else {
        below.setBlockFormat(format);
    }
    cursor.endEditBlock();
    settle(*cursor.document());
    cursor = table->cellAt(0, 0).firstCursorPosition();
}

bool goToNextCell(QTextCursor &cursor)
{
    auto *table = cursor.currentTable();
    if (!table) {
        return false;
    }
    const auto cell = table->cellAt(cursor);
    int row = cell.row();
    int column = cell.column() + 1;
    if (column == table->columns()) {
        column = 0;
        ++row;
    }
    if (row == table->rows()) {
        editTable(cursor, [](QTextTable &edited) {
            edited.appendRows(1);
            decorate(edited);
        });
    }
    cursor = table->cellAt(row, column).lastCursorPosition();
    return true;
}

bool goToPreviousCell(QTextCursor &cursor)
{
    const auto *table = cursor.currentTable();
    if (!table) {
        return false;
    }
    const auto cell = table->cellAt(cursor);
    const int index = (cell.row() * table->columns()) + cell.column() - 1;
    if (index >= 0) {
        cursor = table->cellAt(index / table->columns(), index % table->columns()).lastCursorPosition();
    }
    return true;
}

void addRow(QTextCursor &cursor, const bool below)
{
    editTable(cursor, [&](QTextTable &table) {
        const Range rows = selectedRowsAndColumns(cursor).first;
        table.insertRows(below ? rows.last + 1 : rows.first, 1);
        decorate(table);
    });
}

void addColumn(QTextCursor &cursor, const bool atRight)
{
    editTable(cursor, [&](QTextTable &table) {
        const Range columns = selectedRowsAndColumns(cursor).second;
        table.insertColumns(atRight ? columns.last + 1 : columns.first, 1);
        decorate(table);
    });
}

void removeRows(QTextCursor &cursor)
{
    editTable(cursor, [&](QTextTable &table) {
        const Range rows = selectedRowsAndColumns(cursor).first;
        const bool all = (rows.count() == table.rows());
        table.removeRows(rows.first, rows.count());
        if (!all) { // otherwise the table is gone
            decorate(table);
        }
    });
}

void removeColumns(QTextCursor &cursor)
{
    editTable(cursor, [&](QTextTable &table) {
        const Range columns = selectedRowsAndColumns(cursor).second;
        table.removeColumns(columns.first, columns.count());
    });
}

void removeTable(QTextCursor &cursor)
{
    editTable(cursor, [](QTextTable &table) { table.removeRows(0, table.rows()); });
}

void setTableHeader(QTextCursor &cursor, const bool header)
{
    editTable(cursor, [&](QTextTable &table) {
        table.setFormat(tableFormat(header, table.format().border() > 0));
        decorate(table);
    });
}

void setTableLines(QTextCursor &cursor, const bool lines)
{
    editTable(cursor, [&](QTextTable &table) { table.setFormat(tableFormat(table.format().headerRowCount() > 0, lines)); });
}

// --- Look ---

Look::Look(QTextDocument *document, std::function<QColor(const QString &)> ink)
    : QSyntaxHighlighter(document)
    , m_ink(std::move(ink))
{
}

void Look::highlightBlock(const QString &text)
{
    Q_UNUSED(text)

    const QTextBlock block = currentBlock();
    const Style style = styleOf(block);
    const QTextCursor cursor(block);
    const auto *table = cursor.currentTable();
    const bool inHeader = table && table->cellAt(cursor).row() < table->format().headerRowCount();

    for (auto it = block.begin(); !it.atEnd(); ++it) {
        const auto fragment = it.fragment();
        QTextCharFormat look = sizeFormat(style);
        look.setBackground(Qt::NoBrush); // words typed in a heading of a table take the one of the cell
        if (isBold(style) || inHeader) {
            look.setFontWeight(QFont::Bold);
        }
        if (const QString color = fragment.charFormat().stringProperty(kColorProperty); !color.isEmpty()) {
            look.setForeground(m_ink(color));
        }
        setFormat(fragment.position() - block.position(), fragment.length(), look);
    }
}

} // namespace RichText
