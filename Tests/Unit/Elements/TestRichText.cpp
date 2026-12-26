// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Elements/TestRichText.h"

#include <memory>

#include <QFile>
#include <QRandomGenerator>
#include <QTemporaryDir>
#include <QTest>
#include <QTextBlock>
#include <QTextCursor>
#include <QTextDocument>
#include <QTextLayout>
#include <QTextList>
#include <QTextTable>

#include "App/Element/RichText.h"
#include "Tests/Common/TestUtils.h"

using namespace RichText;

namespace {

/// A document being edited, with its cursor.
struct Editor {
    QTextDocument document;
    QTextCursor cursor{&document};

    explicit Editor(const QString &html = {})
    {
        toDocument(fromHtml(html).value(), document);
        cursor.movePosition(QTextCursor::End);
    }

    QString html() const { return toHtml(fromDocument(document)); }

    /// Selects the first place with \a text, or puts the cursor after it.
    void find(const QString &text, const bool select = true)
    {
        cursor = document.find(text, 0, QTextDocument::FindCaseSensitively);
        QVERIFY2(!cursor.isNull(), qPrintable(text));
        if (!select) {
            cursor.clearSelection();
        }
    }
};

/// The numbers and bullets as the user sees them, with the start of each item.
QStringList markers(const QTextDocument &document)
{
    QStringList result;
    for (auto block = document.begin(); block.isValid(); block = block.next()) {
        if (const auto *list = block.textList()) {
            const bool numbers = list->format().style() == QTextListFormat::ListDecimal;
            result.append((numbers ? list->itemText(block) : QStringLiteral("*")) + block.text().left(3));
        }
    }
    return result;
}

/// The size and weight that a text layout gives to each part of \a block.
QList<std::pair<int, bool>> looks(const QTextBlock &block)
{
    QList<std::pair<int, bool>> result;
    const auto formats = block.layout()->formats();
    for (const auto &range : formats) {
        result.append({range.format.intProperty(QTextFormat::FontPixelSize), range.format.fontWeight() >= QFont::Bold});
    }
    return result;
}

} // namespace

void TestRichText::testHtmlStaysTheSame_data()
{
    QTest::addColumn<QString>("html");

    const auto add = [](const char *name, const QString &html) { QTest::newRow(name) << html; };
    add("empty", "<p></p>");
    add("styles", "<h1>Title</h1><h2>Heading</h2><p>Normal</p><p class=\"small\">Small</p>");
    add("words", "<p>a<b>b</b><i>c</i><u>d</u>e<sub>f</sub><sup>g</sup><span class=\"blue\">h</span></p>");
    add("all at once", "<p><span class=\"purple\"><sub><u><i><b>x</b></i></u></sub></span></p>");
    add("alignment", "<h1 align=\"center\">a</h1><p align=\"right\">b</p><p class=\"small\" align=\"center\">c</p>");
    add("special characters", "<p>1 &lt; 2 &amp; 3 &gt; 2 \u00e7\u00e3\u00f5 \u4e2d\u6587 \U0001F43C</p>");
    add("spaces", "<p>  two  spaces\tand a tab </p>");
    add("line break", "<p>one<br/>two</p>");
    add("empty paragraphs", "<p>a</p><p></p><p></p><p>b</p>");
    add("lists", "<ul><li>a</li><li>b</li></ul><ol><li>c</li><li class=\"heading\">d</li></ol><p>e</p>");
    add("two lists of numbers", "<ol><li>a</li><li>b</li></ol><ol><li>c</li></ol>");
    add("numbers that go on", "<ol><li>a</li></ol><p>b</p><ol start=\"2\"><li>c</li><li>d</li></ol>");
    add("numbers that go on after a table", "<ol><li>a</li></ol><table><tr><td>b</td></tr></table><ol start=\"2\"><li>c</li></ol>");
    add("table", "<p></p><table border=\"1\"><tr><th>a</th><th>b</th></tr><tr><td>c</td><td></td></tr></table><p></p>");
    add("table without lines", "<p>x</p><table><tr><td>a</td></tr></table><p>y</p>");
    add("table with more than words",
        "<p></p><table><tr><td><h2>a</h2></td><td><p>b</p><p>c</p></td></tr>"
        "<tr><td><p align=\"center\">d</p></td><td><ol><li>e</li></ol></td></tr></table><p></p>");
    add("two tables", "<p></p><table><tr><td>a</td></tr></table><p></p><table><tr><td>b</td></tr></table><p></p>");
}

void TestRichText::testHtmlStaysTheSame()
{
    QFETCH(QString, html);

    const auto content = fromHtml(html);
    QVERIFY(content.has_value());
    QCOMPARE(toHtml(*content), html);

    // Also after going through the document where the user edits it
    QTextDocument document;
    toDocument(*content, document);
    QVERIFY(fromDocument(document) == *content);
    QVERIFY(!document.isUndoAvailable());
}

void TestRichText::testHtmlWrittenByHand_data()
{
    QTest::addColumn<QString>("html");
    QTest::addColumn<QString>("expected");

    const auto add = [](const char *name, const QString &html, const QString &expected) { QTest::newRow(name) << html << expected; };
    add("nothing", "", "<p></p>");
    add("loose words", "a <b>b</b>", "<p>a <b>b</b></p>");
    add("other names of tags", "<P><strong>a</strong><em>b</em></P>", "<p><b>a</b><i>b</i></p>");
    add("lines and margins", "\n<h1>a</h1>\n  <p>b\n     c</p>\n<ul>\n <li>d</li>\n</ul>\n", "<h1>a</h1><p>b c</p><ul><li>d</li></ul>");
    add("a table with lines", "<table>\n <tr>\n  <td>a</td>\n </tr>\n</table>", "<p></p><table><tr><td>a</td></tr></table><p></p>");
    add("nbsp", "<p>a&nbsp;b</p>", "<p>a\u00a0b</p>");
    add("unknown tags", "<div>a</div><p><a href=\"x\">b</a><img src=\"x\"/></p>", "<p>a</p><p>b</p>");
    add("unknown class", "<p class=\"huge\"><span class=\"plaid\">a</span></p>", "<p>a</p>");
    add("names in capitals", "<p class=\"SMALL\" align=\"CENTER\"><span class=\"Blue\">a</span></p>",
        "<p class=\"small\" align=\"center\"><span class=\"blue\">a</span></p>");
    add("rows of different sizes", "<table><tr><td>a</td></tr><tr><td>b</td><td>c</td></tr></table>",
        "<p></p><table><tr><td>a</td><td></td></tr><tr><td>b</td><td>c</td></tr></table><p></p>");
    add("table inside another", "<table><tr><td>a<table><tr><td>b</td></tr></table></td><td>c</td></tr></table>",
        "<p></p><table><tr><td>ab</td><td>c</td></tr></table><p></p>");
    add("empty table", "<p>a</p><table></table>", "<p>a</p>");
    add("item without a list", "<li>a</li>", "<ul><li>a</li></ul>");
    add("numbers that start later", "<ol start=\"5\"><li>a</li></ol>", "<ol><li>a</li></ol>");
    add("tags in the wrong places", "<table>x<td>a<td>b</td></td>y<tr><td>c<tr>d</tr></td></tr></table>",
        "<p></p><table><tr><td>ab</td></tr><tr><td>cd</td></tr></table><p></p>");
}

void TestRichText::testHtmlWrittenByHand()
{
    QFETCH(QString, html);
    QFETCH(QString, expected);

    const auto content = fromHtml(html);
    QVERIFY(content.has_value());
    QCOMPARE(toHtml(*content), expected);
}

void TestRichText::testDamagedHtml_data()
{
    QTest::addColumn<QString>("html");
    QTest::newRow("open tag") << "<p>a";
    QTest::newRow("wrong order") << "<b><i>a</b></i>";
    QTest::newRow("loose bracket") << "1 < 2";
    QTest::newRow("unknown entity") << "&bomb;";
    QTest::newRow("closes the outer tag") << "</html><p>a</p><html>";
    QTest::newRow("bad character") << QString("<p>a%1</p>").arg(QChar(1));
}

void TestRichText::testDamagedHtml()
{
    QFETCH(QString, html);
    QVERIFY(!fromHtml(html).has_value());
}

void TestRichText::testHugeTableIsCut()
{
    // One long row and many short ones would take the product of both
    const QString html = "<table><tr>" + QString("<td>a</td>").repeated(5000) + "</tr>" + QString("<tr><td>b</td></tr>").repeated(5000) + "</table>";
    const auto content = fromHtml(html);
    QVERIFY(content.has_value());
    const auto &table = std::get<Table>(content->at(1));
    QCOMPARE(table.rows.size(), 1000);
    QCOMPARE(table.rows.constFirst().size(), 100);
}

void TestRichText::testPlainText()
{
    const auto content = fromPlainText("one\r\ntwo\n\nthree", Style::Small);
    QCOMPARE(toHtml(content), "<p class=\"small\">one</p><p class=\"small\">two</p><p class=\"small\"></p><p class=\"small\">three</p>");
    QCOMPARE(toPlainText(content), "one\ntwo\n\nthree");

    const auto formatted = fromHtml("<h1>Steps</h1><ol><li>a</li><li><b>b</b></li></ol><p>c</p><ol start=\"3\"><li>d</li></ol>"
                                    "<ul><li>e</li></ul><table><tr><td>1</td><td><p>2</p><p>3</p></td></tr></table><p>f<br/>g</p>");
    QCOMPARE(toPlainText(formatted.value()), "Steps\n1. a\n2. b\nc\n3. d\n\u2022 e\n1\t2 3\nf\ng");

    // The empty paragraphs around a table aren't shown
    QCOMPARE(toPlainText(fromHtml("<table><tr><td>a</td></tr></table>").value()), "a");

    // Characters that Qt uses to mark its own objects, and halves of a pair
    const QString strange = QString("a%1%2%3b").arg(QChar(0xfdd0)).arg(QChar(0xfffc)).arg(QChar(0xd83d));
    QCOMPARE(toPlainText(fromPlainText(strange, Style::Normal)), "ab");
}

void TestRichText::testWhatIsPlain()
{
    QVERIFY(isPlain(fromPlainText("", Style::Normal)));
    QVERIFY(isPlain(fromPlainText("one\n\ntwo", Style::Title)));
    for (const auto *html : {"<p>a</p><h1>b</h1>", "<p><b>a</b></p>", "<p>a<i>b</i></p>", "<p align=\"center\">a</p>", "<ul><li>a</li></ul>",
                             "<table><tr><td>a</td></tr></table>", "<p>a<br/>b</p>", "<p><span class=\"blue\">a</span></p>"}) {
        QVERIFY2(!isPlain(fromHtml(html).value()), html);
    }
}

void TestRichText::testMainStyle()
{
    QCOMPARE(mainStyle(fromHtml("<h1>Title</h1><p>With a longer text</p>").value()), Style::Normal);
    QCOMPARE(mainStyle(fromHtml("<h1></h1><p></p>").value()), Style::Title);
    QCOMPARE(mainStyle(fromHtml("<p>a</p><table><tr><td><p class=\"small\">longer</p></td></tr></table>").value()), Style::Small);

    auto content = fromHtml("<h1>a</h1><table><tr><td>b</td></tr></table>").value();
    changeStyles(content, [](const Style style) { return style == Style::Title ? Style::Heading : Style::Small; });
    QCOMPARE(toHtml(content), "<h2>a</h2><table><tr><td><p class=\"small\">b</p></td></tr></table><p class=\"small\"></p>");
}

void TestRichText::testPastedHtml_data()
{
    QTest::addColumn<QString>("html");
    QTest::addColumn<QString>("expected");

    const auto add = [](const char *name, const QString &html, const QString &expected) { QTest::newRow(name) << html << expected; };
    add("words", "<span style=\"font-weight:700; color:red; font-size:40pt; font-family:Courier\">a</span> b", "<p><b>a</b> b</p>");
    add("headings", "<h1>a</h1><h3>b</h3><p>c</p>", "<h1>a</h1><h2>b</h2><p>c</p>");
    add("link", "<p>a <a href=\"https://example.org\">b</a></p>", "<p>a b</p>");
    add("underline and script", "<p><u>a</u><sub>b</sub><sup>c</sup></p>", "<p><u>a</u><sub>b</sub><sup>c</sup></p>");
    add("image", "<p>a<img src=\"x.png\">b</p>", "<p>ab</p>");
    add("not well-formed", "<p>a<br>b<p><b>c", "<p>a<br/>b</p><p><b>c</b></p>");
    add("lists", "<ul><li>a</li></ul><ol type=\"a\"><li>b</li><li>c</li></ol>", "<ul><li>a</li></ul><ol><li>b</li><li>c</li></ol>");
    add("alignment", "<p align=\"center\">a</p><p style=\"text-align:right\">b</p><p align=\"justify\">c</p>",
        "<p align=\"center\">a</p><p align=\"right\">b</p><p>c</p>");
    add("table", "<table><tr><td><b>a</b></td><td><b>b</b></td></tr><tr><td>c</td><td>d</td></tr></table>",
        "<p></p><table border=\"1\"><tr><th><b>a</b></th><th><b>b</b></th></tr><tr><td>c</td><td>d</td></tr></table><p></p>");
    add("table for the layout of a page", "<table><tr><td>a</td></tr></table>", "<p>a</p>");
    add("joined cells", "<table><tr><td colspan=\"2\">a</td></tr><tr><td>b</td><td>c</td></tr></table>",
        "<p></p><table border=\"1\"><tr><td>a</td><td></td></tr><tr><td>b</td><td>c</td></tr></table><p></p>");
}

void TestRichText::testPastedHtml()
{
    QFETCH(QString, html);
    QFETCH(QString, expected);

    // Qt adds empty paragraphs around tables and frames in ways that don't matter here
    QString result = toHtml(fromPastedHtml(html));
    if (!expected.startsWith("<p></p>")) {
        while (result.startsWith("<p></p>")) { result.remove(0, 7); }
        while (result.endsWith("<p></p>")) { result.chop(7); }
    }
    QCOMPARE(result, expected);
}

void TestRichText::testPastedHtmlLoadsNothing()
{
    // A page could otherwise read the user's files, or tell someone that it was pasted
    QTemporaryDir folder;
    QFile styles(folder.filePath("page.css"));
    QVERIFY(styles.open(QIODevice::WriteOnly));
    styles.write("p { font-weight: bold }");
    styles.close();
    const QString link = QUrl::fromLocalFile(styles.fileName()).toString();
    const QString html = QString("<html><head><link rel=\"stylesheet\" type=\"text/css\" href=\"%1\"></head><body><p>a</p></body></html>").arg(link);
    QCOMPARE(toHtml(fromPastedHtml(html)), "<p>a</p>");
}

void TestRichText::testLook()
{
    Editor editor("<h1>a</h1><p>b<b>c</b></p><p class=\"small\">d</p><table><tr><th>e</th></tr><tr><td>f</td></tr></table>");
    QString lastColor;
    Look look(&editor.document, [&lastColor](const QString &color) { lastColor = color; return QColor(1, 2, 3); });
    QCoreApplication::processEvents(); // it starts with the next event, if the document isn't empty
    editor.document.documentLayout();  // without one, Qt doesn't tell about changes

    const auto lookOf = [&](const QString &text) { return looks(editor.document.find(text).block()); };
    using Looks = QList<std::pair<int, bool>>;
    QCOMPARE(lookOf("a"), Looks({{32, true}}));
    QCOMPARE(lookOf("b"), Looks({{15, false}}));
    QCOMPARE(lookOf("d"), Looks({{12, false}}));
    QCOMPARE(lookOf("e"), Looks({{15, true}}));
    QCOMPARE(lookOf("f"), Looks({{15, false}}));

    // It follows every edit, and is no edit itself
    editor.find("a");
    setStyle(editor.cursor, Style::Small);
    QCOMPARE(lookOf("a"), Looks({{12, false}}));
    editor.document.undo();
    QCOMPARE(lookOf("a"), Looks({{32, true}}));
    QVERIFY(!editor.document.isUndoAvailable());
    editor.find("f");
    setTableHeader(editor.cursor, false);
    QCOMPARE(lookOf("e"), Looks({{15, false}}));

    editor.find("b");
    setColor(editor.cursor, "Green");
    QCOMPARE(lastColor, QString("Green"));
    QCOMPARE(editor.document.find("b").block().layout()->formats().constFirst().format.foreground().color(), QColor(1, 2, 3));
}

void TestRichText::testState()
{
    Editor editor("<h1 align=\"center\">Title</h1><ul><li>a<b>b</b><span class=\"blue\">c</span></li></ul>"
                  "<table border=\"1\"><tr><th>d</th></tr></table>");
    editor.find("Title", false);
    State state = stateAt(editor.cursor);
    QCOMPARE(state.style.value(), Style::Title);
    QCOMPARE(state.alignment.value(), Alignment::Center);
    QVERIFY(state.bold && state.alwaysBold && !state.inTable);

    editor.find("b");
    state = stateAt(editor.cursor);
    QVERIFY(state.bold && !state.alwaysBold);
    QCOMPARE(state.list, ListKind::Bullets);
    editor.find("ab");
    QVERIFY2(!stateAt(editor.cursor).bold, "Only a part of the selection is bold");
    editor.find("c");
    QCOMPARE(stateAt(editor.cursor).color.value(), QString("Blue"));
    editor.find("bc");
    QVERIFY(!stateAt(editor.cursor).color.has_value());

    editor.find("d", false);
    state = stateAt(editor.cursor);
    QVERIFY(state.inTable && state.tableHeader && state.tableLines);

    editor.cursor.select(QTextCursor::Document);
    state = stateAt(editor.cursor);
    QVERIFY(!state.style.has_value());
    QVERIFY(!state.alignment.has_value());
    QCOMPARE(state.list, ListKind::None);
}

void TestRichText::testWordFormats()
{
    Editor editor("<p>one two three</p>");
    editor.find("two");
    setBold(editor.cursor, true);
    setItalic(editor.cursor, true);
    setUnderline(editor.cursor, true);
    setScript(editor.cursor, Script::Super);
    setColor(editor.cursor, "Orange");
    QCOMPARE(editor.html(), "<p>one <span class=\"orange\"><sup><u><i><b>two</b></i></u></sup></span> three</p>");
    setBold(editor.cursor, false);
    setItalic(editor.cursor, false);
    setUnderline(editor.cursor, false);
    setScript(editor.cursor, Script::None);
    setColor(editor.cursor, "Default");
    QCOMPARE(editor.html(), "<p>one two three</p>");

    // Without a selection, it is for the words typed next
    editor.cursor.movePosition(QTextCursor::End);
    setBold(editor.cursor, true);
    QVERIFY(stateAt(editor.cursor).bold);
    editor.cursor.insertText("!");
    QCOMPARE(editor.html(), "<p>one two three<b>!</b></p>");
}

void TestRichText::testStyleAndAlignment()
{
    Editor editor("<p>one</p><p>two</p><p>three</p>");
    editor.cursor.setPosition(0);
    editor.cursor.setPosition(4, QTextCursor::KeepAnchor); // up to the start of the second paragraph
    setStyle(editor.cursor, Style::Heading);
    QCOMPARE(editor.html(), "<h2>one</h2><p>two</p><p>three</p>");

    editor.find("two", false);
    setAlignment(editor.cursor, Alignment::Right);
    QCOMPARE(editor.html(), "<h2>one</h2><p align=\"right\">two</p><p>three</p>");
    setAlignment(editor.cursor, Alignment::Left);
    QCOMPARE(editor.html(), "<h2>one</h2><p>two</p><p>three</p>");

    // An empty line has the height of its style before anything is typed there
    Editor empty;
    setStyle(empty.cursor, Style::Title);
    QCOMPARE(empty.cursor.blockCharFormat().intProperty(QTextFormat::FontPixelSize), 32);
    empty.cursor.insertText("x");
    QCOMPARE(empty.html(), "<h1>x</h1>");
}

void TestRichText::testEnter()
{
    Editor editor("<h1>Title</h1>");
    insertParagraph(editor.cursor);
    editor.cursor.insertText("text");
    QCOMPARE(editor.html(), "<h1>Title</h1><p>text</p>");

    // In the middle of a title, both parts are still one
    editor.find("Ti", false);
    insertParagraph(editor.cursor);
    QCOMPARE(editor.html(), "<h1>Ti</h1><h1>tle</h1><p>text</p>");

    // The other styles, the alignment and the look of the words go on, also after an empty line
    Editor small("<p class=\"small\" align=\"center\"><b>a</b></p>");
    insertParagraph(small.cursor);
    insertParagraph(small.cursor);
    small.cursor.insertText("b");
    QCOMPARE(small.html(), "<p class=\"small\" align=\"center\"><b>a</b></p><p class=\"small\" align=\"center\"></p>"
                           "<p class=\"small\" align=\"center\"><b>b</b></p>");

    Editor list("<ol><li>a</li></ol>");
    insertParagraph(list.cursor);
    list.cursor.insertText("b");
    insertParagraph(list.cursor);
    QCOMPARE(list.html(), "<ol><li>a</li><li>b</li><li></li></ol>");
    insertParagraph(list.cursor);
    QCOMPARE(list.html(), "<ol><li>a</li><li>b</li></ol><p></p>");
}

void TestRichText::testLists()
{
    Editor editor("<p>a</p><p>b</p><p>c</p><p>d</p>");
    editor.cursor.setPosition(0);
    editor.cursor.setPosition(3, QTextCursor::KeepAnchor);
    setList(editor.cursor, ListKind::Numbers);
    QCOMPARE(editor.html(), "<ol><li>a</li><li>b</li></ol><p>c</p><p>d</p>");

    // The next paragraph goes on with the list above, and joins the one below
    editor.find("d", false);
    setList(editor.cursor, ListKind::Numbers);
    QCOMPARE(markers(editor.document), QStringList({"1.a", "2.b", "1.d"}));
    editor.find("c", false);
    setList(editor.cursor, ListKind::Numbers);
    QCOMPARE(markers(editor.document), QStringList({"1.a", "2.b", "3.c", "4.d"}));

    editor.cursor.select(QTextCursor::Document);
    setList(editor.cursor, ListKind::Bullets);
    QCOMPARE(editor.html(), "<ul><li>a</li><li>b</li><li>c</li><li>d</li></ul>");
    setList(editor.cursor, ListKind::None);
    QCOMPARE(editor.html(), "<p>a</p><p>b</p><p>c</p><p>d</p>");
    QCOMPARE(editor.document.begin().blockFormat().indent(), 0);

    // Backspace at the start of an item takes it out of the list, without its margin
    Editor back("<ul><li>a</li></ul>");
    QVERIFY(!leaveListAtStart(back.cursor));
    back.cursor.setPosition(0);
    QVERIFY(leaveListAtStart(back.cursor));
    QCOMPARE(back.html(), "<p>a</p>");
    QCOMPARE(back.document.begin().blockFormat().indent(), 0);
}

void TestRichText::testNumbersGoOn()
{
    // A paragraph between two items doesn't start the numbers again
    Editor editor("<ol><li>a</li><li>b</li><li>c</li></ol>");
    editor.find("b", false);
    setList(editor.cursor, ListKind::None);
    QCOMPARE(markers(editor.document), QStringList({"1.a", "2.c"}));
    QCOMPARE(editor.html(), "<ol><li>a</li></ol><p>b</p><ol start=\"2\"><li>c</li></ol>");

    // A list pasted in the middle of another
    editor.find("b", false);
    insertParagraph(editor.cursor);
    insert(editor.cursor, fromHtml("<ol><li>x</li><li>y</li></ol>").value());
    QCOMPARE(markers(editor.document), QStringList({"1.a", "1.x", "2.y", "3.c"}));
    Editor again(editor.html());
    QCOMPARE(markers(again.document), markers(editor.document));

    // Pasted at the end of an item, the others go on with its list
    Editor items("<ol><li>a</li><li>b</li></ol>");
    items.find("a", false);
    insert(items.cursor, fromHtml("<ol><li>x</li><li>y</li></ol>").value());
    QCOMPARE(markers(items.document), QStringList({"1.ax", "2.y", "3.b"}));
}

void TestRichText::testSpaceAboveHeadings()
{
    const auto spaces = [](const QTextDocument &document) {
        QString result;
        for (auto block = document.begin(); block.isValid(); block = block.next()) {
            result += block.text() + QString::number(block.blockFormat().topMargin()) + ' ';
        }
        return result.trimmed();
    };

    // Only between different parts: a text in a single style looks as it always did
    QCOMPARE(spaces(Editor("<h2>a</h2><h2>b</h2><h2>c</h2>").document), "a0 b0 c0");
    QCOMPARE(spaces(Editor("<h1>a</h1><h2>b</h2><p>c</p><p>d</p><h2>e</h2>").document), "a0 b10 c0 d0 e10");
    QCOMPARE(spaces(Editor("<p>a</p><table><tr><td><h2>b</h2><p>c</p><h2>d</h2></td></tr></table><h2>e</h2>").document), "a0 b0 c0 d10 e4");

    // It follows the edits, also the ones that Qt makes, and undoing them takes one step
    Editor editor("<p>a</p><p>b</p><h2>c</h2>");
    editor.find("b", false);
    setStyle(editor.cursor, Style::Heading);
    QCOMPARE(spaces(editor.document), "a0 b10 c0");
    editor.cursor.setPosition(2);
    editor.cursor.beginEditBlock();
    editor.cursor.deletePreviousChar();
    editor.cursor.endEditBlock();
    settle(editor.document);
    QCOMPARE(spaces(editor.document), "ab0 c10");
    editor.document.undo();
    QCOMPARE(spaces(editor.document), "a0 b10 c0");
    editor.document.undo();
    QCOMPARE(spaces(editor.document), "a0 b0 c10");
    QVERIFY(!editor.document.isUndoAvailable());
}

void TestRichText::testInsertTable()
{
    Editor editor("<p>before</p><h1>af</h1>");
    editor.find("a", false);
    insertTable(editor.cursor, 2, 3);
    QCOMPARE(editor.html(), "<p>before</p><h1>a</h1><table border=\"1\"><tr><th></th><th></th><th></th></tr>"
                            "<tr><td></td><td></td><td></td></tr></table><h1>f</h1>");
    QVERIFY(editor.cursor.currentTable());
    QCOMPARE(editor.cursor.currentTable()->cellAt(editor.cursor).column(), 0);
    editor.cursor.insertText("x");
    QVERIFY(editor.html().contains("<th>x</th>"));

    // Not inside another one
    const QString before = editor.html();
    insertTable(editor.cursor, 1, 1);
    QCOMPARE(editor.html(), before);

    editor.document.undo();
    editor.document.undo();
    QCOMPARE(editor.html(), "<p>before</p><h1>af</h1>");

    // Before an item: the table comes above it, and nothing else gets a number
    Editor item("<ol><li>a</li><li>b</li></ol>");
    item.find("b", false);
    item.cursor.movePosition(QTextCursor::StartOfBlock);
    insertTable(item.cursor, 1, 1);
    QCOMPARE(markers(item.document), QStringList({"1.a", "2.b"}));

    // At the end of a heading or a list, what comes below the table is a normal paragraph
    Editor list("<ol><li>a</li></ol>");
    insertTable(list.cursor, 1, 1);
    QCOMPARE(list.html(), "<ol><li>a</li></ol><table border=\"1\"><tr><th></th></tr></table><p></p>");
}

void TestRichText::testTableCells()
{
    Editor editor("<table><tr><td>a</td><td>b</td></tr></table>");
    editor.find("a", false);
    QVERIFY(goToNextCell(editor.cursor));
    QCOMPARE(editor.cursor.block().text(), QString("b"));
    QVERIFY(goToNextCell(editor.cursor));
    editor.cursor.insertText("c");
    QCOMPARE(editor.html(), "<p></p><table><tr><td>a</td><td>b</td></tr><tr><td>c</td><td></td></tr></table><p></p>");
    QVERIFY(goToPreviousCell(editor.cursor));
    QCOMPARE(editor.cursor.block().text(), QString("b"));
    QVERIFY(goToPreviousCell(editor.cursor));
    QVERIFY(goToPreviousCell(editor.cursor)); // stays in the first one
    QCOMPARE(editor.cursor.block().text(), QString("a"));

    editor.cursor.setPosition(0);
    QVERIFY(!goToNextCell(editor.cursor));
    QVERIFY(!goToPreviousCell(editor.cursor));

    // A style for some cells only
    Editor cells("<table><tr><td>a</td><td>b</td></tr><tr><td>c</td><td>d</td></tr></table>");
    cells.find("a", false);
    auto *table = cells.cursor.currentTable();
    cells.cursor.setPosition(table->cellAt(1, 0).lastPosition(), QTextCursor::KeepAnchor);
    QVERIFY(cells.cursor.hasComplexSelection());
    setStyle(cells.cursor, Style::Small);
    setBold(cells.cursor, true);
    QVERIFY(stateAt(cells.cursor).bold);
    QCOMPARE(cells.html(), "<p></p><table><tr><td><p class=\"small\"><b>a</b></p></td><td>b</td></tr>"
                           "<tr><td><p class=\"small\"><b>c</b></p></td><td>d</td></tr></table><p></p>");
    // Each cell has its own list
    setList(cells.cursor, ListKind::Numbers);
    QCOMPARE(markers(cells.document), QStringList({"1.a", "1.c"}));
}

void TestRichText::testTableRowsAndColumns()
{
    const QString original = "<p></p><table border=\"1\"><tr><th>a</th><th>b</th></tr><tr><td>c</td><td>d</td></tr></table><p></p>";
    const auto after = [&](const QString &place, const std::function<void(QTextCursor &)> &edit) {
        Editor editor(original);
        editor.find(place, false);
        edit(editor.cursor);
        const QString result = editor.html();
        editor.document.undo();
        [&] { QCOMPARE(editor.html(), original); }();
        return result;
    };

    QCOMPARE(after("c", [](QTextCursor &c) { addRow(c, false); }),
             "<p></p><table border=\"1\"><tr><th>a</th><th>b</th></tr><tr><td></td><td></td></tr><tr><td>c</td><td>d</td></tr></table><p></p>");
    QCOMPARE(after("a", [](QTextCursor &c) { addRow(c, false); }),
             "<p></p><table border=\"1\"><tr><th></th><th></th></tr><tr><td>a</td><td>b</td></tr><tr><td>c</td><td>d</td></tr></table><p></p>");
    QCOMPARE(after("d", [](QTextCursor &c) { addRow(c, true); }),
             "<p></p><table border=\"1\"><tr><th>a</th><th>b</th></tr><tr><td>c</td><td>d</td></tr><tr><td></td><td></td></tr></table><p></p>");
    QCOMPARE(after("a", [](QTextCursor &c) { addColumn(c, true); }),
             "<p></p><table border=\"1\"><tr><th>a</th><th></th><th>b</th></tr><tr><td>c</td><td></td><td>d</td></tr></table><p></p>");
    QCOMPARE(after("a", [](QTextCursor &c) { addColumn(c, false); }),
             "<p></p><table border=\"1\"><tr><th></th><th>a</th><th>b</th></tr><tr><td></td><td>c</td><td>d</td></tr></table><p></p>");
    QCOMPARE(after("a", removeRows), "<p></p><table border=\"1\"><tr><th>c</th><th>d</th></tr></table><p></p>");
    QCOMPARE(after("a", removeColumns), "<p></p><table border=\"1\"><tr><th>b</th></tr><tr><td>d</td></tr></table><p></p>");
    QVERIFY(!after("a", removeTable).contains("table"));
    QCOMPARE(after("c", [](QTextCursor &c) { setTableHeader(c, false); }), QString(original).replace("th>", "td>"));
    QCOMPARE(after("c", [](QTextCursor &c) { setTableLines(c, false); }), QString(original).remove(" border=\"1\""));

    // All rows or columns take the table with them
    const auto selectAll = [](QTextCursor &cursor) {
        const auto *table = cursor.currentTable();
        cursor.setPosition(table->cellAt(0, 0).firstPosition());
        cursor.setPosition(table->cellAt(1, 1).lastPosition(), QTextCursor::KeepAnchor);
    };
    QVERIFY(!after("a", [&](QTextCursor &c) { selectAll(c); removeRows(c); }).contains("table"));
    QVERIFY(!after("a", [&](QTextCursor &c) { selectAll(c); removeColumns(c); }).contains("table"));

    // The heading has a background, and only it
    Editor editor(original);
    editor.find("a", false);
    const auto *table = editor.cursor.currentTable();
    addRow(editor.cursor, false);
    QVERIFY(table->cellAt(0, 0).format().background().style() != Qt::NoBrush);
    QVERIFY(table->cellAt(1, 0).format().background().style() == Qt::NoBrush);
}

void TestRichText::testInsertContent()
{
    const auto after = [](const QString &html, const QString &place, const QString &pasted) {
        Editor editor(html);
        editor.find(place, false);
        insert(editor.cursor, fromHtml(pasted).value());
        editor.cursor.insertText("|");
        return editor.html();
    };

    QCOMPARE(after("<h1>ab</h1>", "a", "<p>x<i>y</i></p>"), "<h1>ax<i>y|</i>b</h1>");
    QCOMPARE(after("<h1>ab</h1>", "a", "<p>x</p><p class=\"small\">y</p>"), "<h1>ax</h1><p class=\"small\">y|b</p>");
    QCOMPARE(after("<p>ab</p>", "a", "<table><tr><td>x</td></tr></table>"), "<p>a</p><table><tr><td>x</td></tr></table><p>|b</p>");
    QCOMPARE(after("<h1>ab</h1>", "a", "<table><tr><td>x</td></tr></table>"), "<h1>a</h1><table><tr><td>x</td></tr></table><h1>|b</h1>");
    // A table can't go inside another, so only its words do
    QCOMPARE(after("<table><tr><td>a</td></tr></table>", "a", "<table><tr><td>x</td><td>y</td></tr></table>").count("<table"), 1);

    Editor empty;
    insert(empty.cursor, fromHtml("<h1>a</h1><p>b</p>").value());
    QCOMPARE(empty.html(), "<h1>a</h1><p>b</p>");

    Editor replaced("<p>one two three</p>");
    replaced.find("two");
    insert(replaced.cursor, fromHtml("<b>2</b>").value());
    QCOMPARE(replaced.html(), "<p>one <b>2</b> three</p>");
}

void TestRichText::testCopySelection()
{
    Editor editor("<h1>Title</h1><p>one <b>two</b></p><ol><li>a</li><li>b</li></ol><table border=\"1\"><tr><th>c</th><th>d</th></tr><tr><td>e</td><td>f</td></tr></table>");
    editor.cursor.select(QTextCursor::Document);
    QCOMPARE(toHtml(fromSelection(editor.cursor)), editor.html());

    editor.find("two");
    QCOMPARE(toHtml(fromSelection(editor.cursor)), "<p><b>two</b></p>");

    editor.find("Title");
    editor.cursor.setPosition(editor.cursor.anchor() + 2);
    editor.cursor.movePosition(QTextCursor::NextBlock, QTextCursor::KeepAnchor);
    editor.cursor.movePosition(QTextCursor::Right, QTextCursor::KeepAnchor, 3);
    QCOMPARE(toHtml(fromSelection(editor.cursor)), "<h1>tle</h1><p>one</p>");

    // From the middle of an item on, it is still one
    editor.cursor.setPosition(editor.document.find("two").position());
    editor.find("a", false);
    editor.cursor.movePosition(QTextCursor::NextBlock, QTextCursor::KeepAnchor);
    editor.cursor.movePosition(QTextCursor::EndOfBlock, QTextCursor::KeepAnchor);
    QCOMPARE(toHtml(fromSelection(editor.cursor)), "<ol><li></li><li>b</li></ol>");

    // Two cells of the same column
    editor.find("c", false);
    const auto *table = editor.cursor.currentTable();
    QVERIFY(table);
    editor.cursor.setPosition(table->cellAt(1, 0).lastPosition(), QTextCursor::KeepAnchor);
    const QString cells = toHtml(fromSelection(editor.cursor));
    QVERIFY2(cells.contains(">c<") && cells.contains(">e<") && !cells.contains(">d<"), qPrintable(cells));
}

void TestRichText::testRandomEdits()
{
    // What is saved must be what the user saw, whatever was done before, and undo must bring all of it back
    const QString start = "<h1>Title</h1><p>some <b>bold</b> words</p><ol><li>one</li><li>two</li><li>three</li></ol>"
                          "<table border=\"1\"><tr><th>a</th><th>b</th></tr><tr><td>c</td><td>d</td></tr></table><p>end</p>";
    const QStringList pieces{"<p>x</p>", "<h2>y</h2><p></p>", "<ol><li>p</li><li>q</li></ol>", "<ul><li>r</li></ul><p>s</p>",
                             "<table><tr><td>t</td><td>u</td></tr></table>", "<ol><li>v</li></ol><ol><li>w</li></ol>"};

    for (quint32 seed = 1; seed <= 40; ++seed) {
        QRandomGenerator random(seed);
        Editor editor(start);
        auto &cursor = editor.cursor;
        QStringList done;

        for (int step = 0; step < 25; ++step) {
            const auto place = [&] { return random.bounded(editor.document.characterCount()); };
            cursor.setPosition(place());
            if (random.bounded(2)) {
                cursor.setPosition(place(), QTextCursor::KeepAnchor);
            }
            const auto kind = static_cast<ListKind>(random.bounded(3));
            const bool yes = random.bounded(2);
            const int edit = random.bounded(22);
            done.append(QString("%1 at %2-%3").arg(edit).arg(cursor.anchor()).arg(cursor.position()));
            const QString before = editor.html();
            const int steps = editor.document.availableUndoSteps();
            switch (edit) {
            case 0: setBold(cursor, yes); break;
            case 1: setItalic(cursor, yes); break;
            case 2: setScript(cursor, static_cast<Script>(random.bounded(3))); break;
            case 3: setColor(cursor, yes ? "Blue" : ""); break;
            case 4: setStyle(cursor, static_cast<Style>(random.bounded(4))); break;
            case 5: setAlignment(cursor, static_cast<Alignment>(random.bounded(3))); break;
            case 6: case 7: setList(cursor, kind); break;
            case 8: case 9: insertParagraph(cursor); break;
            case 10: leaveListAtStart(cursor); break;
            case 11: insertTable(cursor, 1 + random.bounded(3), 1 + random.bounded(3)); break;
            case 12: goToNextCell(cursor); break;
            case 13: addRow(cursor, yes); break;
            case 14: addColumn(cursor, yes); break;
            case 15: removeRows(cursor); break;
            case 16: removeColumns(cursor); break;
            case 17: setTableHeader(cursor, yes); break;
            case 18: insert(cursor, fromHtml(pieces.at(random.bounded(static_cast<int>(pieces.size())))).value()); break;
            case 19: cursor.insertText("typed"); break;
            case 20: cursor.deletePreviousChar(); break;
            case 21: insert(cursor, fromSelection(cursor)); break;
            }
            if (edit == 19 || edit == 20) {
                settle(editor.document); // these two are edits of Qt
            }

            const auto message = [&] { return QString("Seed %1, after %2\n%3").arg(seed).arg(done.join(", "), editor.html()).toUtf8(); };
            const Content content = fromDocument(editor.document);
            const auto read = fromHtml(toHtml(content));
            QVERIFY2(read && *read == content, message().constData());
            QTextDocument again;
            toDocument(content, again);
            QVERIFY2(fromDocument(again) == content, message().constData());
            QVERIFY2(markers(again) == markers(editor.document), message().constData());
            stateAt(cursor); // must work anywhere

            // Each edit is one step. Qt joins the words typed one after the other, so not those.
            if (edit < 19 && editor.document.availableUndoSteps() != steps) {
                const QString after = editor.html();
                editor.document.undo();
                QVERIFY2(editor.html() == before, message().constData());
                editor.document.redo();
                QVERIFY2(editor.html() == after, message().constData());
            }
        }

        while (editor.document.isUndoAvailable()) {
            editor.document.undo();
        }
        QVERIFY2(editor.html() == Editor(start).html(), QString("Seed %1: undo of %2").arg(seed).arg(done.join(", ")).toUtf8().constData());
    }
}
