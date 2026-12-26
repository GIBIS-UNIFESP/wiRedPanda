// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Elements/TestText.h"

#include <cmath>
#include <limits>
#include <memory>

#include <QAbstractTextDocumentLayout>
#include <QCheckBox>
#include <QClipboard>
#include <QComboBox>
#include <QCursor>
#include <QEnterEvent>
#include <QGraphicsSceneDragDropEvent>
#include <QGraphicsTextItem>
#include <QGuiApplication>
#include <QKeySequence>
#include <QLineEdit>
#include <QMimeData>
#include <QShortcut>
#include <QTest>
#include <QTextBlock>
#include <QTextCursor>
#include <QTextDocument>
#include <QTextLayout>
#include <QTextTable>

#include "App/Core/ThemeManager.h"
#include "App/Element/AnnotationHandle.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/ElementLabel.h"
#include "App/Element/GraphicElements/InputSwitch.h"
#include "App/Element/GraphicElements/Led.h"
#include "App/Element/GraphicElements/Text.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/Scene/GraphicsView.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/UI/ElementEditor.h"
#include "Tests/Common/TestUtils.h"

namespace {

/// A visible workspace with one text, to use the real mouse and keyboard on it.
struct Canvas {
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    GraphicsView *view = scene->view();
    Text *text = new Text;

    Canvas()
    {
        workspace.resize(900, 700);
        workspace.show();
        workspace.activateWindow();
        scene->addItem(text);
        scene->setSceneRect(-200, -200, 900, 700);
        view->centerOn(150, 100);
    }

    bool ready() { return QTest::qWaitForWindowActive(&workspace); }
    QPoint toView(const QPointF &scenePos) const { return view->mapFromScene(scenePos); }
    QPointF middle() const { return text->sceneBoundingRect().center(); }
    void click(const QPointF &p) { QTest::mouseClick(view->viewport(), Qt::LeftButton, {}, toView(p)); }
    void doubleClick(const QPointF &p)
    {
        click(p);
        QTest::mouseDClick(view->viewport(), Qt::LeftButton, {}, toView(p));
        QTest::mouseRelease(view->viewport(), Qt::LeftButton, {}, toView(p));
    }
    void type(const QString &keys) { QTest::keyClicks(view, keys); }
    void key(Qt::Key key, Qt::KeyboardModifiers modifiers = {}) { QTest::keyClick(view, key, modifiers); }
    /// Presses the keys that do \a action on this platform, because those of macOS are different.
    void key(const QKeySequence::StandardKey action) { QTest::keySequence(view, QKeySequence(action)); }
    void settle() { QCoreApplication::processEvents(); }
};

AnnotationHandle *handleOf(Text *text)
{
    for (auto *child : text->childItems()) {
        if (child->type() == AnnotationHandle::Type) {
            return static_cast<AnnotationHandle *>(child);
        }
    }
    return nullptr;
}

QGraphicsTextItem *bodyOf(Text *text)
{
    for (auto *child : text->childItems()) {
        if (auto *body = qgraphicsitem_cast<QGraphicsTextItem *>(child)) {
            return body;
        }
    }
    return nullptr;
}

QString htmlOf(const Text &text) { return RichText::toHtml(text.content()); }

void setHtml(Text &text, const QString &html) { text.setContent(RichText::fromHtml(html).value()); }

/// Contrast as defined by the WCAG, which asks for at least 4.5 in normal text.
double contrast(const QColor &a, const QColor &b)
{
    const auto luminance = [](const QColor &c) {
        const auto part = [](const float channel) {
            const double v = static_cast<double>(channel);
            return v <= 0.03928 ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4);
        };
        return 0.2126 * part(c.redF()) + 0.7152 * part(c.greenF()) + 0.0722 * part(c.blueF());
    };
    const double x = luminance(a);
    const double y = luminance(b);
    return ((std::max)(x, y) + 0.05) / ((std::min)(x, y) + 0.05);
}

/// Saves \a from as a file would, and loads it into \a to.
void copyThroughFile(const Text &from, Text &to)
{
    QByteArray data;
    QDataStream out(&data, QIODevice::WriteOnly);
    Serialization::writePandaHeader(out);
    from.save(out, {.purpose = SerializationPurpose::PortableFile});

    Scene scene;
    QHash<quint64, Port *> portMap;
    QDataStream in(&data, QIODevice::ReadOnly);
    const auto version = Serialization::readPandaHeader(in);
    auto context = scene.deserializationContext(portMap, version, SerializationPurpose::PortableFile);
    to.load(in, context);
}

} // namespace

void TestText::testDefaults()
{
    Text text;
    QCOMPARE(text.style(), Text::Style::Normal);
    QCOMPARE(text.color(), QString("Default"));
    QCOMPARE(text.textWidth(), Text::kAutoWidth);
    QVERIFY(!text.hasBackground());
    QVERIFY(!text.isEditing());
    QVERIFY(!handleOf(&text)->isVisible());

    // Where the label of any other element starts
    text.setLabel("Hello");
    QVERIFY(text.boundingRect().contains(QPointF(0, 64)));
    QVERIFY2(text.boundingRect().top() > 50, "There must be no empty box above the words");
}

void TestText::testTypingSeveralLines()
{
    Canvas canvas;
    QVERIFY(canvas.ready());

    canvas.doubleClick(canvas.middle());
    QVERIFY(canvas.text->isEditing());

    canvas.type("First line");
    canvas.key(Qt::Key_Return);
    canvas.type("second one");
    QVERIFY2(canvas.text->isEditing(), "Enter starts a new line, it doesn't end the edit");
    canvas.key(Qt::Key_Escape);
    canvas.settle();

    QVERIFY(!canvas.text->isEditing());
    QCOMPARE(canvas.text->label(), QString("First line\nsecond one"));
    QCOMPARE(canvas.scene->undoStack()->count(), 1);

    canvas.scene->undoStack()->undo();
    QCOMPARE(canvas.text->label(), QString());
    QCOMPARE(bodyOf(canvas.text)->toPlainText(), QString());
    canvas.scene->undoStack()->redo();
    QCOMPARE(bodyOf(canvas.text)->toPlainText(), QString("First line\nsecond one"));

    // Ctrl+Enter ends it too, and an edit that changes nothing leaves no undo step
    canvas.doubleClick(canvas.middle());
    QVERIFY(canvas.text->isEditing());
    canvas.key(Qt::Key_Return, Qt::ControlModifier);
    canvas.settle();
    QVERIFY(!canvas.text->isEditing());
    QCOMPARE(canvas.scene->undoStack()->count(), 1);
}

void TestText::testTypingKeysStayInTheText()
{
    Canvas canvas;
    QVERIFY(canvas.ready());
    auto *input = new InputSwitch;
    input->setPos(300, 0);
    input->setTrigger(QKeySequence("A"));
    canvas.scene->addItem(input);

    // The main window has shortcuts on these keys
    int shortcuts = 0;
    for (const auto key : {Qt::Key_Escape, Qt::Key_Delete}) {
        auto *shortcut = new QShortcut(QKeySequence(key), &canvas.workspace);
        connect(shortcut, &QShortcut::activated, &canvas.workspace, [&shortcuts] { ++shortcuts; });
    }

    canvas.doubleClick(canvas.middle());
    QVERIFY(canvas.text->isEditing());
    const QPointF before = canvas.text->pos();
    canvas.type("a bx");
    canvas.key(Qt::Key_Left);
    canvas.key(Qt::Key_Delete);

    QCOMPARE(input->isOn(), false);
    QCOMPARE(canvas.text->pos(), before);
    QCOMPARE(bodyOf(canvas.text)->toPlainText(), QString("a b"));

    canvas.key(Qt::Key_Escape);
    canvas.settle();
    QCOMPARE(canvas.text->label(), QString("a b"));
    QCOMPARE(shortcuts, 0);

    // Once done, the keys control the circuit again
    canvas.type("a");
    QCOMPARE(input->isOn(), true);
}

void TestText::testClickElsewhereKeepsTheText()
{
    Canvas canvas;
    QVERIFY(canvas.ready());

    canvas.doubleClick(canvas.middle());
    canvas.type("Kept");
    canvas.click(canvas.middle()); // inside: moves the text cursor
    QVERIFY(canvas.text->isEditing());

    canvas.click({400, 300});
    canvas.settle();
    QVERIFY(!canvas.text->isEditing());
    QCOMPARE(canvas.text->label(), QString("Kept"));
    QCOMPARE(canvas.scene->undoStack()->count(), 1);
}

void TestText::testPasteKeepsSupportedFormatting()
{
    Canvas canvas;
    QVERIFY(canvas.ready());
    auto *mime = new QMimeData;
    mime->setHtml("<p style=\"font-family:Courier; font-size:40pt; color:red; background:yellow\"><b>Bold</b> <a href=\"x\">words</a></p>");
    mime->setText("Bold words");
    QGuiApplication::clipboard()->setMimeData(mime);

    canvas.doubleClick(canvas.middle());
    canvas.key(Qt::Key_V, Qt::ControlModifier);
    // Only the words, from a program that offers nothing else
    canvas.key(Qt::Key_Return);
    QGuiApplication::clipboard()->setText("1 < 2\nend");
    canvas.key(Qt::Key_V, Qt::ControlModifier);
    canvas.key(Qt::Key_Escape);
    canvas.settle();

    QCOMPARE(htmlOf(*canvas.text), QString("<p><b>Bold</b> words</p><p>1 &lt; 2</p><p>end</p>"));
    QCOMPARE(canvas.text->label(), QString("Bold words\n1 < 2\nend"));
    QGuiApplication::clipboard()->clear();
}

void TestText::testCopyBetweenTexts()
{
    Canvas canvas;
    QVERIFY(canvas.ready());
    const QString html = "<h1>Title</h1><p><span class=\"blue\">blue</span></p><table border=\"1\"><tr><th>a</th></tr><tr><td>b</td></tr></table><p></p>";
    setHtml(*canvas.text, html);
    auto *other = new Text;
    canvas.scene->addItem(other);
    other->setPos(300, 0);

    canvas.scene->startInlineEdit(canvas.text);
    canvas.key(Qt::Key_A, Qt::ControlModifier);
    canvas.key(Qt::Key_C, Qt::ControlModifier);
    QVERIFY2(QGuiApplication::clipboard()->text().startsWith("Title\nblue\na"), qPrintable(QGuiApplication::clipboard()->text()));
    canvas.key(Qt::Key_X, Qt::ControlModifier);
    canvas.scene->startInlineEdit(other);
    canvas.key(Qt::Key_V, Qt::ControlModifier);
    canvas.key(Qt::Key_Escape);
    canvas.settle();

    QCOMPARE(canvas.text->label(), QString());
    QCOMPARE(htmlOf(*other), html);
    QGuiApplication::clipboard()->clear();
}

void TestText::testDropWords()
{
    Canvas canvas;
    QVERIFY(canvas.ready());
    setHtml(*canvas.text, "<p>one two</p>");
    auto *body = bodyOf(canvas.text);

    const auto drop = [&](const QMimeData &data, const int position, QWidget *source) {
        const QTextLine line = body->document()->begin().layout()->lineAt(0);
        QGraphicsSceneDragDropEvent event(QEvent::GraphicsSceneDrop);
        event.setWidget(canvas.view->viewport());
        event.setSource(source);
        event.setMimeData(&data);
        event.setPos(QPointF(line.cursorToX(position), line.height() / 2));
        event.setPossibleActions(Qt::CopyAction | Qt::MoveAction);
        event.setProposedAction(Qt::MoveAction);
        event.setDropAction(Qt::MoveAction);
        canvas.scene->sendEvent(body, &event);
        return event.isAccepted();
    };

    // From another program: only while the text is being edited, and only the supported formatting
    QMimeData web;
    web.setHtml("<span style=\"font-size:40pt; font-weight:bold\">big</span>");
    QVERIFY(!drop(web, 4, nullptr));
    canvas.scene->startInlineEdit(canvas.text);
    QVERIFY(drop(web, 4, nullptr));
    QCOMPARE(RichText::toHtml(RichText::fromDocument(*body->document())), QString("<p>one <b>big</b>two</p>"));
    QCOMPARE(body->document()->find("big").charFormat().intProperty(QTextFormat::FontPixelSize), 15);

    // Selected words that the user drags to another place
    QTextCursor cursor = canvas.text->textCursor();
    cursor.setPosition(0);
    cursor.setPosition(4, QTextCursor::KeepAnchor);
    canvas.text->setTextCursor(cursor);
    QMimeData words;
    words.setText("one ");
    QVERIFY(drop(words, 2, canvas.view->viewport())); // on itself: nothing happens
    QCOMPARE(body->toPlainText(), QString("one bigtwo"));
    QVERIFY(drop(words, 7, canvas.view->viewport()));
    canvas.scene->commitInlineEdit();
    QCOMPARE(htmlOf(*canvas.text), QString("<p><b>big</b>one two</p>"));

    // An element isn't words
    canvas.scene->startInlineEdit(canvas.text);
    QMimeData element;
    element.setData("application/x-wiredpanda-dragdrop", "x");
    QVERIFY(!drop(element, 1, nullptr));
    QCOMPARE(body->toPlainText(), QString("bigone two"));
}

void TestText::testFormattingKeys()
{
    Canvas canvas;
    QVERIFY(canvas.ready());
    // The main window has shortcuts on some of these keys
    int shortcuts = 0;
    for (const auto key : {Qt::Key_B, Qt::Key_I, Qt::Key_U, Qt::Key_Z}) {
        auto *shortcut = new QShortcut(QKeySequence(Qt::CTRL | key), &canvas.workspace);
        connect(shortcut, &QShortcut::activated, &canvas.workspace, [&shortcuts] { ++shortcuts; });
    }

    canvas.doubleClick(canvas.middle());
    canvas.type("a");
    canvas.key(Qt::Key_B, Qt::ControlModifier);
    canvas.type("b");
    canvas.key(Qt::Key_B, Qt::ControlModifier);
    canvas.key(Qt::Key_I, Qt::ControlModifier);
    canvas.type("c");
    canvas.key(Qt::Key_I, Qt::ControlModifier);
    canvas.key(Qt::Key_U, Qt::ControlModifier);
    canvas.type("d");
    canvas.key(Qt::Key_Escape);
    canvas.settle();
    QCOMPARE(htmlOf(*canvas.text), QString("<p>a<b>b</b><i>c</i><u>d</u></p>"));
    QCOMPARE(shortcuts, 0);
}

void TestText::testTabInTables()
{
    Canvas canvas;
    QVERIFY(canvas.ready());
    setHtml(*canvas.text, "<p>x</p><table><tr><td>a</td><td>b</td></tr></table>");
    canvas.scene->startInlineEdit(canvas.text);
    QTextCursor cursor = canvas.text->textCursor();
    cursor.setPosition(0);
    canvas.text->setTextCursor(cursor);

    canvas.key(Qt::Key_Down);
    QVERIFY(canvas.text->textCursor().currentTable());
    canvas.key(Qt::Key_Tab);
    canvas.type("1");
    canvas.key(Qt::Key_Tab); // the table grows
    canvas.type("2");
    canvas.key(Qt::Key_Backtab, Qt::ShiftModifier);
    canvas.type("3");
    QVERIFY(canvas.text->isEditing());
    canvas.key(Qt::Key_Escape);
    canvas.settle();
    const QString html = htmlOf(*canvas.text);
    QVERIFY2(html.contains("<tr><td>2</td><td></td></tr>"), qPrintable(html));
    QVERIFY2(html.contains('1') && html.contains('3') && html.contains('b'), qPrintable(html));

    // Anywhere else it is a tab, as in any text
    canvas.scene->startInlineEdit(canvas.text);
    cursor = canvas.text->textCursor();
    cursor.setPosition(0);
    canvas.text->setTextCursor(cursor);
    canvas.key(Qt::Key_Tab);
    canvas.key(Qt::Key_Escape);
    canvas.settle();
    QVERIFY(canvas.text->label().startsWith("\tx"));
}

void TestText::testTypingAroundTables()
{
    // The empty paragraphs around a table take no space, but there must be a way to type there
    Canvas canvas;
    QVERIFY(canvas.ready());
    setHtml(*canvas.text, "<table><tr><td>a</td></tr></table>");
    const qreal onlyTable = canvas.text->boundingRect().height();

    canvas.scene->startInlineEdit(canvas.text);
    // The text cursor is a bar across the table, just outside of it
    const auto bar = [&] { return RichText::barBesideTable(canvas.text->textCursor()); };
    const auto word = [&] {
        const auto *document = canvas.text->textCursor().document();
        return document->documentLayout()->blockBoundingRect(document->find("a").block());
    };
    canvas.key(QKeySequence::MoveToStartOfDocument);
    QVERIFY(bar().width() > word().width());
    QVERIFY(bar().bottom() < word().top() && word().top() - bar().bottom() < 8);
    canvas.key(QKeySequence::MoveToEndOfDocument);
    QVERIFY(bar().top() > word().bottom() && bar().top() - word().bottom() < 8);
    canvas.key(Qt::Key_Up);
    QVERIFY(bar().isEmpty());

    canvas.key(QKeySequence::MoveToStartOfDocument);
    canvas.type("above");
    QVERIFY(bar().isEmpty());
    canvas.key(QKeySequence::MoveToEndOfDocument);
    canvas.type("below");
    canvas.key(Qt::Key_Escape);
    canvas.settle();
    QCOMPARE(htmlOf(*canvas.text), QString("<p>above</p><table><tr><td>a</td></tr></table><p>below</p>"));
    QVERIFY(canvas.text->boundingRect().height() > onlyTable + 20);
}

void TestText::testUndoWhileTyping()
{
    Canvas canvas;
    QVERIFY(canvas.ready());
    canvas.doubleClick(canvas.middle());
    canvas.type("one");
    canvas.key(Qt::Key_B, Qt::ControlModifier);
    canvas.type("two");
    canvas.key(Qt::Key_Z, Qt::ControlModifier);
    QCOMPARE(bodyOf(canvas.text)->toPlainText(), QString("one"));
    canvas.key(Qt::Key_Z, Qt::ControlModifier);
    canvas.key(Qt::Key_Z, Qt::ControlModifier);
    canvas.key(Qt::Key_Z, Qt::ControlModifier);
    QVERIFY2(canvas.text->isEditing(), "There is nothing left to undo, and the circuit isn't touched");
    QCOMPARE(bodyOf(canvas.text)->toPlainText(), QString());
    QCOMPARE(canvas.scene->undoStack()->count(), 0);
    canvas.key(Qt::Key_Escape);
}

void TestText::testJoiningParagraphs()
{
    const QString html = "<p>a</p><h2>b</h2><h2>c</h2><p>d</p>";
    Canvas canvas;
    QVERIFY(canvas.ready());
    setHtml(*canvas.text, html);
    canvas.scene->startInlineEdit(canvas.text);
    const auto now = [&] { return RichText::toHtml(RichText::fromDocument(*canvas.text->textCursor().document())); };
    const auto goTo = [&](const int position) {
        QTextCursor cursor = canvas.text->textCursor();
        cursor.setPosition(position);
        canvas.text->setTextCursor(cursor);
    };

    goTo(2);
    canvas.key(Qt::Key_Backspace);
    QCOMPARE(now(), QString("<p>ab</p><h2>c</h2><p>d</p>"));
    QVERIFY(canvas.text->textCursor().block().next().blockFormat().topMargin() > 0);
    canvas.key(Qt::Key_Z, Qt::ControlModifier);
    QCOMPARE(now(), html);
    QVERIFY(!canvas.text->textCursor().document()->isUndoAvailable());

    goTo(1);
    canvas.key(Qt::Key_Delete);
    QCOMPARE(now(), QString("<p>ab</p><h2>c</h2><p>d</p>"));
    canvas.key(Qt::Key_Z, Qt::ControlModifier);
    QCOMPARE(now(), html);
    QVERIFY(!canvas.text->textCursor().document()->isUndoAvailable());
}

void TestText::testDeletedWhileTyping()
{
    Canvas canvas;
    QVERIFY(canvas.ready());
    canvas.scene->startInlineEdit(canvas.text);
    canvas.type("Gone");
    canvas.text->setSelected(true);

    canvas.scene->deleteAction();
    canvas.settle();
    QVERIFY(!canvas.scene->isInlineEditing());
    QCOMPARE(canvas.scene->elements().size(), 0);

    // Undoing the deletion brings back what had been typed
    canvas.scene->undoStack()->undo();
    QCOMPARE(canvas.scene->elements().size(), 1);
    QCOMPARE(canvas.scene->elements().constFirst()->label(), QString("Gone"));

    // An element that vanishes in the middle of an edit is not touched again
    auto *second = new Text;
    canvas.scene->addItem(second);
    canvas.scene->startInlineEdit(second);
    canvas.scene->removeItem(second);
    delete second;
    canvas.scene->commitInlineEdit();
    canvas.settle();
    QVERIFY(!canvas.scene->isInlineEditing());
}

void TestText::testDropPlacesTextAtCursorAndStartsTyping()
{
    Canvas canvas;
    QVERIFY(canvas.ready());
    ElementLabel label(ElementFactory::pixmap(ElementType::Text), ElementType::Text, QString());

    canvas.scene->addItem(label.mimeData(), QPointF(200, 160));
    canvas.settle();

    Text *added = nullptr;
    for (auto *element : canvas.scene->elements()) {
        if (element != canvas.text) {
            added = qobject_cast<Text *>(element);
        }
    }
    QVERIFY(added);
    QCOMPARE(added->mapToScene(0, 64), QPointF(200, 160));
    QVERIFY(added->isEditing());

    canvas.type("Hi");
    canvas.key(Qt::Key_Escape);
    canvas.settle();
    QCOMPARE(added->label(), QString("Hi"));
}

void TestText::testEndsUnderAPointerThatNeverMoved()
{
    // As in a window that opens under the mouse: it's over the text, but the view has had no mouse event
    Canvas canvas;
    QVERIFY(canvas.ready());
    canvas.scene->startInlineEdit(canvas.text);
    canvas.type("Some words");

    const QPoint pointer = QCursor::pos();
    const QPoint inView = canvas.view->mapFromGlobal(pointer);
    canvas.text->setPos(canvas.text->pos() + canvas.view->mapToScene(inView) - canvas.middle());
    QEnterEvent enter(inView, canvas.workspace.mapFromGlobal(pointer), pointer);
    QCoreApplication::sendEvent(canvas.view, &enter);
    QVERIFY(canvas.view->underMouse());
    QCOMPARE(canvas.view->itemAt(inView), bodyOf(canvas.text));

    canvas.scene->commitInlineEdit();
    QCOMPARE(canvas.text->label(), QString("Some words"));
}

void TestText::testLongTextWrapsByItself()
{
    Text text;
    text.setLabel("Short");
    const QRectF shortBox = text.boundingRect();
    text.setLabel(QString("several words ").repeated(20));
    QVERIFY(text.boundingRect().width() > shortBox.width());
    QVERIFY(text.boundingRect().width() < 460);
    QVERIFY(text.boundingRect().height() > 3 * shortBox.height() / 2);

    text.setTextWidth(120);
    QVERIFY(text.boundingRect().width() < 160);

    // A word longer than the box goes on in the next line: nothing is hidden or sticks out
    text.setTextWidth(48);
    text.setLabel("Incomprehensibilities");
    QVERIFY(text.boundingRect().width() < 80);
    QVERIFY(text.boundingRect().height() > 2 * shortBox.height() - 20);
    QVERIFY(text.boundingRect().contains(bodyOf(&text)->mapRectToParent(bodyOf(&text)->boundingRect())));
}

void TestText::testHandleSetsTheWidth()
{
    Canvas canvas;
    QVERIFY(canvas.ready());
    canvas.text->setLabel(QString("several words ").repeated(10));
    canvas.click(canvas.middle());
    auto *handle = handleOf(canvas.text);
    QVERIFY(handle->isVisible());

    const QPointF before = canvas.text->pos();
    const QPointF from = handle->scenePos();
    const QPointF to(canvas.text->x() + 200, from.y());
    auto *viewport = canvas.view->viewport();
    QTest::mousePress(viewport, Qt::LeftButton, {}, canvas.toView(from));
    QTest::mouseMove(viewport, canvas.toView((from + to) / 2));
    QTest::mouseMove(viewport, canvas.toView(to));
    QTest::mouseRelease(viewport, Qt::LeftButton, {}, canvas.toView(to));

    QCOMPARE(canvas.text->pos(), before);
    QVERIFY2(qAbs(canvas.text->textWidth() - 190) <= 8, qPrintable(QString::number(canvas.text->textWidth())));
    QCOMPARE(canvas.scene->undoStack()->count(), 1);

    canvas.scene->undoStack()->undo();
    QCOMPARE(canvas.text->textWidth(), Text::kAutoWidth);
    canvas.scene->undoStack()->redo();
    QVERIFY(canvas.text->textWidth() > 0);

    // Double-clicking the handle fits the width to the text, and a plain click does nothing
    canvas.doubleClick(handle->scenePos());
    QCOMPARE(canvas.text->textWidth(), Text::kAutoWidth);
    QVERIFY(!canvas.text->isEditing());
    QCOMPARE(canvas.scene->undoStack()->count(), 2);
    canvas.click(handle->scenePos());
    QCOMPARE(canvas.scene->undoStack()->count(), 2);
}

void TestText::testStylesChangeTheSize()
{
    Text text;
    text.setLabel("Sample");
    qreal previous = 1000;
    for (const auto style : {Text::Style::Title, Text::Style::Heading, Text::Style::Normal, Text::Style::Small}) {
        text.setStyle(style);
        QVERIFY(text.boundingRect().height() < previous);
        previous = text.boundingRect().height();
    }
}

void TestText::testTableWiderThanTheText()
{
    // A table can't be narrower than its words: the box grows, instead of letting it stick out
    Text text;
    QString row;
    for (int i = 0; i < 12; ++i) {
        row += "<td>Column</td>";
    }
    setHtml(text, "<p>x</p><table border=\"1\"><tr>" + row + "</tr></table>");
    QVERIFY(text.boundingRect().width() > 460);
    const auto *body = bodyOf(&text);
    QVERIFY(text.boundingRect().contains(body->mapRectToParent(QRectF(QPointF(), body->document()->size()))));

    // Beside a small table, long paragraphs still wrap at the readable limit
    setHtml(text, "<p>" + QString("several words ").repeated(20) + "</p><table><tr><td>a</td></tr></table>");
    QVERIFY(text.boundingRect().width() < 460);
}

void TestText::testAlignmentUsesTheWholeWidth()
{
    Text text;
    setHtml(text, "<p>A long line of words</p><p align=\"right\">end</p><p align=\"center\">mid</p>");
    const auto *document = bodyOf(&text)->document();
    const auto area = [&](const int block) {
        const auto line = document->findBlockByNumber(block).layout()->lineAt(0);
        return line.naturalTextRect();
    };
    QVERIFY(text.boundingRect().width() < 300);
    QVERIFY(qAbs(area(1).right() - area(0).right()) < 3);
    QVERIFY(qAbs(area(2).center().x() - area(0).center().x()) < 3);

    // Also in a text that never wraps, as in older files
    text.setTextWidth(Text::kSingleLine);
    QVERIFY(qAbs(area(1).right() - area(0).right()) < 3);
}

void TestText::testColorsFollowTheTheme()
{
    const auto theme = ThemeManager::theme();
    const auto restore = qScopeGuard([theme] { ThemeManager::setTheme(theme); });

    Text text;
    for (const auto mode : {Theme::Light, Theme::Dark}) {
        ThemeManager::setTheme(mode);
        const auto &attributes = ThemeManager::attributes();
        for (const auto &color : text.availableColors()) {
            text.setColor(color);
            QCOMPARE(text.color(), color);
            for (const bool background : {false, true}) {
                text.setBackground(background);
                const QColor under = background ? attributes.annotationFill(color) : attributes.m_sceneBgBrush;
                const double ratio = contrast(bodyOf(&text)->defaultTextColor(), under);
                QVERIFY2(ratio >= 4.5, qPrintable(QString("%1, background %2: %3").arg(color).arg(background).arg(ratio)));
            }
        }
    }
}

void TestText::testWordColorsAreReadableOnNotes()
{
    const auto theme = ThemeManager::theme();
    const auto restore = qScopeGuard([theme] { ThemeManager::setTheme(theme); });

    Text text;
    for (const auto mode : {Theme::Light, Theme::Dark}) {
        for (const auto &note : text.availableColors()) {
            for (const auto &word : text.availableColors()) {
                text.setColor(note);
                setHtml(text, QString("<p><span class=\"%1\">word</span></p>").arg(word.toLower()));
                for (const bool background : {false, true}) {
                    // The theme changes last, to see that the words follow it
                    ThemeManager::setTheme(mode == Theme::Light ? Theme::Dark : Theme::Light);
                    text.setBackground(background);
                    ThemeManager::setTheme(mode);
                    text.updateTheme();
                    const auto &attributes = ThemeManager::attributes();
                    const auto formats = bodyOf(&text)->document()->begin().layout()->formats();
                    QCOMPARE(formats.size(), 1);
                    const auto &format = formats.constFirst().format;
                    const QColor ink = format.hasProperty(QTextFormat::ForegroundBrush) ? format.foreground().color() : bodyOf(&text)->defaultTextColor();
                    const QColor under = background ? attributes.annotationFill(note) : attributes.m_sceneBgBrush;
                    const double ratio = contrast(ink, under);
                    QVERIFY2(ratio >= 4.5, qPrintable(QString("%1 on %2, background %3: %4").arg(word, note).arg(background).arg(ratio)));
                }
            }
        }
    }
}

void TestText::testRotationKeepsTextUpright()
{
    WorkSpace workspace;
    auto *text = new Text;
    workspace.scene()->addItem(text);
    text->setLabel("Upright");
    const QRectF before = text->sceneBoundingRect();
    text->setRotation(90);
    text->setFlippedX(true);
    QCOMPARE(text->sceneBoundingRect(), before);
}

void TestText::testSaveAndLoad()
{
    Text original;
    original.setLabel("Line one\nLine two \u00e7\u00e3\u00f5");
    original.setStyle(Text::Style::Heading);
    original.setColor("Orange");
    original.setBackground(true);
    original.setTextWidth(200);

    Text loaded;
    copyThroughFile(original, loaded);
    QCOMPARE(loaded.label(), original.label());
    QCOMPARE(loaded.style(), Text::Style::Heading);
    QCOMPARE(loaded.color(), QString("Orange"));
    QCOMPARE(loaded.hasBackground(), true);
    QCOMPARE(loaded.textWidth(), 200.0);

    // The formatting too, and it can become plain again
    const QString html = "<h1>Title</h1><ol><li>a</li></ol><table border=\"1\"><tr><th>b</th></tr></table><p></p>";
    setHtml(original, html);
    copyThroughFile(original, loaded);
    QCOMPARE(htmlOf(loaded), html);
    QCOMPARE(loaded.label(), QString("Title\n1. a\nb"));

    // The defaults of a new text are kept too, instead of turning into those of an old one
    Text plain;
    copyThroughFile(plain, loaded);
    QCOMPARE(loaded.style(), Text::Style::Normal);
    QCOMPARE(loaded.textWidth(), Text::kAutoWidth);
    plain.setLabel("Plain");
    copyThroughFile(plain, loaded);
    QCOMPARE(htmlOf(loaded), QString("<p>Plain</p>"));
}

void TestText::testPlainTextsAreSavedAsBefore()
{
    Text text;
    text.setLabel("One\n\nTwo");
    text.setStyle(Text::Style::Heading);
    QMap<QString, QVariant> map;
    text.saveProperties(map);
    QCOMPARE(map.value("textStyle").toString(), QString("Heading"));
    QVERIFY2(!map.contains("textHtml"), "Only a text with formatting needs it");

    // What an older version shows of a text with formatting: its words, in the style of most of them
    setHtml(text, "<h1>Title</h1><p>a <b>longer</b> paragraph</p>");
    map.clear();
    text.saveProperties(map);
    QCOMPARE(map.value("textStyle").toString(), QString("Normal"));
    QCOMPARE(map.value("textHtml").toString(), htmlOf(text));
    QCOMPARE(text.label(), QString("Title\na longer paragraph"));
}

void TestText::testDamagedFormattingKeepsTheWords()
{
    Text text;
    text.setLabel("The words");
    text.loadProperties({{"textStyle", "Title"}, {"textHtml", "<p>broken"}});
    QCOMPARE(text.label(), QString("The words"));
    QCOMPARE(htmlOf(text), QString("<h1>The words</h1>"));
}

void TestText::testTextsFromOlderVersions()
{
    // Older versions saved no text properties, and drew the words small and on one line
    Text text;
    text.setLabel(QString("several words ").repeated(20));
    text.loadProperties({});
    QCOMPARE(text.style(), Text::Style::Small);
    QCOMPARE(text.color(), QString("Default"));
    QVERIFY(!text.hasBackground());
    QCOMPARE(text.textWidth(), Text::kSingleLine);
    QVERIFY(text.boundingRect().height() < 35);
}

void TestText::testInvalidPropertiesAreCorrected()
{
    Text text;
    text.loadProperties({{"textStyle", "Huge"}, {"textColor", "Plaid"}, {"textWidth", 1e12}});
    QCOMPARE(text.style(), Text::Style::Small);
    QCOMPARE(text.color(), QString("Default"));
    QVERIFY(text.textWidth() <= 4000);

    text.setTextWidth(std::numeric_limits<double>::quiet_NaN());
    QCOMPARE(text.textWidth(), Text::kAutoWidth);
    text.setTextWidth(std::numeric_limits<double>::infinity());
    QCOMPARE(text.textWidth(), Text::kAutoWidth);
    text.setTextWidth(-50);
    QVERIFY(text.textWidth() > 0);
}

void TestText::testPanelChangesTheText()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *text = new Text;
    scene->addItem(text);
    text->setLabel("One\nTwo");

    ElementEditor editor;
    editor.setScene(scene);
    text->setSelected(true);

    auto *background = editor.findChild<QCheckBox *>("checkBoxTextBackground");
    auto *color = editor.findChild<QComboBox *>("comboBoxColor");
    auto *label = editor.findChild<QLineEdit *>("lineEditElementLabel");
    QVERIFY2(label->isHidden(), "The words are edited on the canvas");
    QCOMPARE(color->count(), 6);
    QCOMPARE(scene->undoStack()->count(), 0);

    color->setCurrentIndex(color->findData("Blue"));
    QCOMPARE(text->color(), QString("Blue"));
    background->click();
    QVERIFY(text->hasBackground());
    QCOMPARE(text->label(), QString("One\nTwo"));

    // F2 in the panel starts the edit there
    editor.renameAction();
    QVERIFY(text->isEditing());
    bodyOf(text)->setPlainText("From the canvas");
    scene->commitInlineEdit();
    color->setCurrentIndex(color->findData("Green"));
    QCOMPARE(text->label(), QString("From the canvas"));

    // An ordinary element gets the ordinary panel back
    auto *led = new Led;
    scene->addItem(led);
    scene->clearSelection();
    led->setSelected(true);
    QVERIFY(background->isHidden());
    QVERIFY(!label->isHidden());
    QCOMPARE(color->count(), 5);

    // Together with a text, it is only the ordinary element that could be renamed
    text->setSelected(true);
    QVERIFY(label->isHidden());
    editor.setScene(nullptr);
}

void TestText::testPanelKeepsTheFormatting()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *text = new Text;
    scene->addItem(text);
    const QString html = "<h1>Title</h1><p>a <b>b</b></p>";
    setHtml(*text, html);

    ElementEditor editor;
    editor.setScene(scene);
    text->setSelected(true);
    auto *color = editor.findChild<QComboBox *>("comboBoxColor");
    color->setCurrentIndex(color->findData("Blue"));
    editor.findChild<QCheckBox *>("checkBoxTextBackground")->click();
    QCOMPARE(htmlOf(*text), html);
    scene->undoStack()->undo();
    scene->undoStack()->undo();
    QCOMPARE(htmlOf(*text), html);
    scene->undoStack()->redo();
    QCOMPARE(htmlOf(*text), html);
    editor.setScene(nullptr);
}

void TestText::testPanelFollowsUndo()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *text = new Text;
    scene->addItem(text);

    ElementEditor editor;
    editor.setScene(scene);
    text->setSelected(true);

    auto *background = editor.findChild<QCheckBox *>("checkBoxTextBackground");
    auto *color = editor.findChild<QComboBox *>("comboBoxColor");
    background->click();
    QVERIFY(text->hasBackground());
    scene->undoStack()->undo();
    QVERIFY(!text->hasBackground());
    QVERIFY(!background->isChecked());
    color->setCurrentIndex(color->findData("Blue"));
    QVERIFY2(!text->hasBackground(), "Changing the color must not bring back the undone background");

    scene->undoStack()->undo();
    QCOMPARE(color->currentData().toString(), QString("Default"));
    scene->undoStack()->redo();
    QCOMPARE(color->currentData().toString(), QString("Blue"));
    editor.setScene(nullptr);
}

void TestText::testPanelWithDifferentTexts()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *a = new Text;
    auto *b = new Text;
    scene->addItem(a);
    scene->addItem(b);
    a->setLabel("A");
    b->setLabel("B");
    a->setStyle(Text::Style::Title);
    b->setBackground(true);

    ElementEditor editor;
    editor.setScene(scene);
    a->setSelected(true);
    b->setSelected(true);

    auto *background = editor.findChild<QCheckBox *>("checkBoxTextBackground");
    QCOMPARE(background->checkState(), Qt::PartiallyChecked);

    // Changing the color of both leaves everything else as it was
    auto *color = editor.findChild<QComboBox *>("comboBoxColor");
    color->setCurrentIndex(color->findData("Purple"));
    QCOMPARE(a->color(), QString("Purple"));
    QCOMPARE(b->color(), QString("Purple"));
    QCOMPARE(a->label(), QString("A"));
    QCOMPARE(b->label(), QString("B"));
    QCOMPARE(a->style(), Text::Style::Title);
    QCOMPARE(b->style(), Text::Style::Normal);
    QVERIFY(!a->hasBackground());
    QVERIFY(b->hasBackground());

    background->click();
    QVERIFY(a->hasBackground());
    QVERIFY(b->hasBackground());
    editor.setScene(nullptr);
}

void TestText::testPanelHidesColorsThatDiffer()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *text = new Text;
    auto *led = new Led;
    scene->addItem(text);
    scene->addItem(led);

    ElementEditor editor;
    editor.setScene(scene);
    text->setSelected(true);
    led->setSelected(true);
    QVERIFY(editor.findChild<QComboBox *>("comboBoxColor")->isHidden());
    editor.setScene(nullptr);
}

void TestText::testShortcutsStepThroughStylesAndColors()
{
    WorkSpace workspace;
    auto *scene = workspace.scene();
    auto *text = new Text;
    scene->addItem(text);
    text->setSelected(true);

    scene->nextMainPropShortcut();
    QCOMPARE(text->style(), Text::Style::Heading);
    scene->nextMainPropShortcut();
    scene->nextMainPropShortcut();
    QCOMPARE(text->style(), Text::Style::Title);
    scene->prevMainPropShortcut();
    QCOMPARE(text->style(), Text::Style::Heading);

    scene->prevSecndPropShortcut();
    QCOMPARE(text->color(), QString("Purple"));
    scene->nextSecndPropShortcut();
    QCOMPARE(text->color(), QString("Default"));
}
