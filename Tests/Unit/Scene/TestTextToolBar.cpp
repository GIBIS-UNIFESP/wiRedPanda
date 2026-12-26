// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Scene/TestTextToolBar.h"

#include <QGraphicsTextItem>
#include <QMenu>
#include <QPointer>
#include <QScopeGuard>
#include <QScrollBar>
#include <QTest>
#include <QTextCursor>
#include <QTextDocument>
#include <QTextTable>
#include <QTimer>
#include <QToolButton>
#include <QWheelEvent>
#include <QWidgetAction>

#include "App/Core/ThemeManager.h"
#include "App/Element/GraphicElements/Text.h"
#include "App/Scene/GraphicsView.h"
#include "App/Scene/Scene.h"
#include "App/Scene/TextToolBar.h"
#include "App/Scene/Workspace.h"
#include "Tests/Common/TestUtils.h"

namespace {

/// A visible workspace with one text that is being edited.
struct Editing {
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    GraphicsView *view = scene->view();
    Text *text = new Text;

    explicit Editing(const QString &html = QStringLiteral("<p>one two</p>"))
    {
        workspace.resize(1100, 700);
        workspace.show();
        workspace.activateWindow();
        scene->addItem(text);
        text->setContent(RichText::fromHtml(html).value());
        scene->setSceneRect(-500, -500, 1500, 1500);
        view->centerOn(150, 100);
    }

    bool start()
    {
        const bool active = QTest::qWaitForWindowActive(&workspace);
        scene->startInlineEdit(text);
        QCoreApplication::processEvents();
        return active && bar();
    }

    TextToolBar *bar() const { return workspace.findChild<TextToolBar *>(); }
    QToolButton *button(const char *name) const { return bar()->findChild<QToolButton *>(name); }
    void click(const char *name) { QTest::mouseClick(button(name), Qt::LeftButton); }
    void type(const QString &keys) { QTest::keyClicks(view, keys); }

    /// Selects the first place with \a words, or puts the cursor after it.
    void find(const QString &words, const bool select = true)
    {
        QTextCursor cursor = text->textCursor().document()->find(words, 0, QTextDocument::FindCaseSensitively);
        QVERIFY2(!cursor.isNull(), qPrintable(words));
        if (!select) {
            cursor.clearSelection();
        }
        text->setTextCursor(cursor);
        QCoreApplication::processEvents();
    }

    /// Opens the menu of a button with the mouse, and runs \a use on it. Older versions of Qt only
    /// return from the press when the menu closes.
    void inMenu(const char *name, const std::function<void(QMenu *)> &use, const bool closeAfter = true)
    {
        // A menu ignores a click where the mouse was when it opened. Before the first move Qt has no such place, and
        // Qt 6.8.2, which Debian 13 has, then ignores every click on the menu.
        QTest::mouseMove(button(name));

        bool used = false;
        QTimer::singleShot(0, &workspace, [&] {
            auto *menu = qobject_cast<QMenu *>(QApplication::activePopupWidget());
            if (menu) {
                use(menu);
                used = true;
                if (closeAfter) {
                    menu->close();
                }
            }
        });
        // Not with click(), which would send the release to a button that use has deleted
        const QPointer<QToolButton> pressed = button(name);
        QTest::mousePress(pressed, Qt::LeftButton);
        if (pressed) {
            QTest::mouseRelease(pressed, Qt::LeftButton);
        }
        QVERIFY2(TestUtils::waitFor([&used] { return used; }), name);

        // Without a desktop, as in CI on Linux, the menu becomes the active window after it closes, and the text
        // gets no Tab. qWaitForWindowActive() doesn't see that, because the menu belongs to the workspace.
        QCoreApplication::processEvents();
        workspace.activateWindow();
        QVERIFY(TestUtils::waitFor([this] { return view->hasFocus(); }));
    }

    /// Chooses the item \a item of a menu, as the mouse does.
    void choose(const char *name, const QString &item)
    {
        inMenu(name, [&item](QMenu *menu) {
            const auto actions = menu->actions();
            const auto it = std::find_if(actions.cbegin(), actions.cend(), [&](const QAction *action) { return action->text() == item; });
            QVERIFY2(it != actions.cend(), qPrintable(item));
            const QPoint place = menu->actionGeometry(*it).center();
            auto *widget = menu->childAt(place) ? menu->childAt(place) : menu;
            QTest::mouseClick(widget, Qt::LeftButton, {}, widget->mapFrom(menu, place));
        });
    }

    QString html() const { return RichText::toHtml(RichText::fromDocument(*text->textCursor().document())); }

    QString finish()
    {
        scene->commitInlineEdit();
        QCoreApplication::processEvents();
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete); // the toolbar
        return RichText::toHtml(text->content());
    }
};

} // namespace

void TestTextToolBar::testOnlyWhileEditing()
{
    Editing editing;
    QVERIFY(!editing.bar());
    QVERIFY(editing.start());
    QVERIFY(editing.bar()->isVisible());

    QTest::keyClick(editing.view, Qt::Key_Escape);
    QCoreApplication::processEvents();
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    QVERIFY(!editing.bar());

    // It goes away with the text too, or with the whole canvas
    editing.scene->startInlineEdit(editing.text);
    QVERIFY(editing.bar());
    editing.text->setSelected(true);
    editing.scene->deleteAction();
    QCoreApplication::processEvents();
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    QVERIFY(!editing.bar());
    editing.scene->undoStack()->undo();
    editing.scene->startInlineEdit(editing.scene->elements().constFirst());
    QVERIFY(editing.bar());
}

void TestTextToolBar::testDestroyedWithAnOpenMenu()
{
    auto editing = std::make_unique<Editing>();
    QVERIFY(editing->start());
    editing->inMenu("textStyle", [&](QMenu *menu) {
        QVERIFY(menu->isVisible());
        delete editing->bar();
    }, false);
    QVERIFY(editing->text->isEditing());
    editing->type("!");
    QCOMPARE(editing->finish(), QString("<p>one two!</p>"));
}

void TestTextToolBar::testButtonsKeepTheKeyboard()
{
    Editing editing;
    QVERIFY(editing.start());
    editing.find("two");
    editing.click("textBold");
    editing.click("textItalic");
    QVERIFY(editing.text->isEditing());
    editing.type("three");
    editing.click("textBold");
    editing.click("textItalic");
    editing.click("textSuperscript");
    editing.type("4");
    QCOMPARE(editing.finish(), QString("<p>one <i><b>three</b></i><sup>4</sup></p>"));
}

void TestTextToolBar::testButtonsShowTheFormatting()
{
    Editing editing("<h1>Title</h1><p><b>A</b><i>B</i><u>C</u><sub>D</sub><sup>E</sup></p><ul><li>F</li></ul><ol><li>G</li></ol>");
    QVERIFY(editing.start());

    const auto checked = [&] {
        QStringList names;
        const auto buttons = editing.bar()->findChildren<QToolButton *>();
        for (const auto *button : buttons) {
            if (button->isChecked()) {
                names.append(button->objectName().mid(4));
            }
        }
        return names.join(' ');
    };
    editing.find("Title");
    QCOMPARE(checked(), QString("Bold"));
    QVERIFY2(!editing.button("textBold")->isEnabled(), "A title is always bold");
    QCOMPARE(editing.button("textStyle")->text(), QString("Title"));

    const QList<std::pair<const char *, const char *>> expected{{"A", "Bold"},        {"B", "Italic"},  {"C", "Underline"}, {"D", "Subscript"},
                                                               {"E", "Superscript"}, {"F", "Bullets"}, {"G", "Numbers"}};
    for (const auto &[words, name] : expected) {
        editing.find(words);
        QCOMPARE(checked(), QString(name));
        QVERIFY(editing.button("textBold")->isEnabled());
        QCOMPARE(editing.button("textStyle")->text(), QString("Normal"));
    }

    // The buttons follow the arrow keys and Ctrl+A too
    QTest::keyClick(editing.view, Qt::Key_Up);
    QCOMPARE(checked(), QString("Bullets"));
    QTest::keyClick(editing.view, Qt::Key_A, Qt::ControlModifier);
    QCOMPARE(checked(), QString());
    QCOMPARE(editing.button("textStyle")->text(), QString());

    // Everyone can know what they do
    const auto buttons = editing.bar()->findChildren<QToolButton *>();
    QCOMPARE(buttons.size(), 11 + 6); // with the ones in the menu of colors
    for (const auto *button : buttons) {
        QVERIFY2(!button->toolTip().isEmpty() && !button->accessibleName().isEmpty(), qPrintable(button->objectName()));
    }
}

void TestTextToolBar::testStyleMenu()
{
    Editing editing("<p>one</p><p>two</p>");
    QVERIFY(editing.start());
    editing.find("one", false);
    editing.choose("textStyle", "Title");
    QVERIFY(editing.text->isEditing());
    QCOMPARE(editing.button("textStyle")->text(), QString("Title"));
    editing.inMenu("textStyle", [](QMenu *menu) {
        QStringList items;
        const auto actions = menu->actions();
        for (const auto *action : actions) {
            items.append(action->text() + (action->isChecked() ? " *" : ""));
        }
        QCOMPARE(items, QStringList({"Title *", "Heading", "Normal", "Small"}));
        QVERIFY(actions.at(0)->font().pixelSize() > actions.at(1)->font().pixelSize());
        QVERIFY(actions.at(2)->font().pixelSize() > actions.at(3)->font().pixelSize());
    });
    QVERIFY(editing.text->isEditing());

    QTest::keyClick(editing.view, Qt::Key_A, Qt::ControlModifier);
    editing.inMenu("textStyle", [](QMenu *menu) {
        const auto actions = menu->actions();
        for (const auto *action : actions) {
            QVERIFY2(!action->isChecked(), "Two styles are selected");
        }
    });
    editing.choose("textStyle", "Small");
    QCOMPARE(editing.finish(), QString("<p class=\"small\">one</p><p class=\"small\">two</p>"));
}

void TestTextToolBar::testColorMenu()
{
    Editing editing;
    QVERIFY(editing.start());
    editing.find("two");
    editing.inMenu("textColor", [](QMenu *menu) {
        QVERIFY(menu->findChild<QToolButton *>("Default")->isChecked());
        QTest::mouseClick(menu->findChild<QToolButton *>("Orange"), Qt::LeftButton);
        QVERIFY(!menu->isVisible());
    });
    QCOMPARE(editing.html(), QString("<p>one <span class=\"orange\">two</span></p>"));
    editing.inMenu("textColor", [](QMenu *menu) {
        QVERIFY(menu->findChild<QToolButton *>("Orange")->isChecked());
        QVERIFY(!menu->findChild<QToolButton *>("Default")->isChecked());
        QTest::mouseClick(menu->findChild<QToolButton *>("Default"), Qt::LeftButton);
    });
    editing.type("2");
    QCOMPARE(editing.finish(), QString("<p>one 2</p>"));
}

void TestTextToolBar::testAlignmentMenu()
{
    Editing editing;
    QVERIFY(editing.start());
    editing.choose("textAlignment", "Center");
    QCOMPARE(editing.html(), QString("<p align=\"center\">one two</p>"));
    editing.choose("textAlignment", "Right");
    editing.click("textBullets");
    QCOMPARE(editing.html(), QString("<ul><li align=\"right\">one two</li></ul>"));
    editing.click("textNumbers");
    editing.click("textNumbers");
    editing.choose("textAlignment", "Left");
    QCOMPARE(editing.finish(), QString("<p>one two</p>"));
}

void TestTextToolBar::testNewTable()
{
    Editing editing;
    QVERIFY(editing.start());
    editing.find("two", false);
    editing.inMenu("textTable", [](QMenu *menu) {
        QCOMPARE(menu->actions().size(), 1);
        auto *picker = qobject_cast<QWidgetAction *>(menu->actions().constFirst())->defaultWidget();
        const QPoint cell(10 + (2 * 24) + 12, 10 + 24 + 12); // third column, second row
        QTest::mouseMove(picker, cell);
        QTest::mouseClick(picker, Qt::LeftButton, {}, cell);
        QVERIFY(!menu->isVisible());
    });
    QVERIFY(editing.text->isEditing());
    editing.type("a");
    QTest::keyClick(editing.view, Qt::Key_Tab);
    editing.type("b");
    QCOMPARE(editing.finish(), QString("<p>one two</p><table border=\"1\"><tr><th>a</th><th>b</th><th></th></tr>"
                                       "<tr><td></td><td></td><td></td></tr></table><p></p>"));
}

void TestTextToolBar::testTableMenu()
{
    Editing editing("<table border=\"1\"><tr><th>a</th></tr></table>");
    QVERIFY(editing.start());
    editing.find("a", false);
    editing.choose("textTable", "Add row below");
    editing.choose("textTable", "Add row above");
    editing.type("top");
    editing.choose("textTable", "Add column at the right");
    editing.choose("textTable", "Add column at the left");
    QCOMPARE(editing.text->textCursor().currentTable()->rows(), 3);
    QCOMPARE(editing.text->textCursor().currentTable()->columns(), 3);
    editing.find("a", false);
    editing.choose("textTable", "Remove row");
    editing.find("top", false);
    editing.choose("textTable", "Remove column");
    QCOMPARE(editing.html(), QString("<p></p><table border=\"1\"><tr><th></th><th></th></tr><tr><td></td><td></td></tr></table><p></p>"));
    editing.type("x");
    editing.choose("textTable", "First row is a heading");
    editing.choose("textTable", "Show lines");
    editing.inMenu("textTable", [](QMenu *menu) {
        const auto actions = menu->actions();
        for (const auto *action : actions) {
            QVERIFY(!action->isChecked());
        }
    });
    QVERIFY(!editing.html().contains("border") && !editing.html().contains("th>"));
    editing.choose("textTable", "Remove table");
    QCOMPARE(editing.finish().count("table"), 0);
}

void TestTextToolBar::testWholeEditIsOneUndoStep()
{
    Editing editing;
    QVERIFY(editing.start());
    const int before = editing.scene->undoStack()->count();
    editing.find("one");
    editing.click("textBold");
    editing.choose("textStyle", "Heading");
    editing.click("textBullets");
    editing.finish();
    QCOMPARE(editing.scene->undoStack()->count(), before + 1);
    editing.scene->undoStack()->undo();
    QCOMPARE(RichText::toHtml(editing.text->content()), QString("<p>one two</p>"));

    // Formatting and going back is no change
    editing.scene->startInlineEdit(editing.text);
    editing.click("textBullets");
    editing.click("textBullets");
    editing.finish();
    QCOMPARE(editing.scene->undoStack()->index(), before);
}

void TestTextToolBar::testStaysOverTheText()
{
    Editing editing;
    QVERIFY(editing.start());
    const auto *viewport = editing.view->viewport();
    const auto area = [&] {
        const auto *bar = editing.bar();
        return QRect(viewport->mapFrom(bar->parentWidget(), bar->pos()), bar->size());
    };
    const auto textArea = [&] { return editing.view->mapFromScene(editing.text->sceneBoundingRect()).boundingRect(); };

    // Above the text, at any zoom, and with the same size
    const QSize size = area().size();
    QVERIFY(area().bottom() < textArea().top());
    QVERIFY(textArea().top() - area().bottom() < 20);
    QVERIFY(qAbs(area().left() - textArea().left()) <= 1);
    editing.view->zoomIn();
    editing.view->zoomIn();
    QCOMPARE(area().size(), size);
    QVERIFY(area().bottom() < textArea().top());
    QVERIFY(textArea().top() - area().bottom() < 20);

    // Below it, if there is no space above, or it would hide what the user types
    auto *scroll = editing.view->verticalScrollBar();
    scroll->setValue(scroll->value() + textArea().top() - 20);
    QVERIFY(textArea().top() >= 0);
    QVERIFY(area().top() > textArea().bottom());

    // Inside the canvas, even if the text isn't
    auto *side = editing.view->horizontalScrollBar();
    side->setValue(side->value() + textArea().left() - viewport->width() + 50);
    QVERIFY(viewport->rect().contains(area()));
    scroll->setValue(scroll->value() + 400);
    QVERIFY(viewport->rect().contains(area()));
    editing.workspace.resize(700, 400);
    QCoreApplication::processEvents();
    QVERIFY(viewport->rect().contains(area()));

    // Over a text taller than the canvas, away from the text cursor
    editing.text->setLabel({});
    editing.scene->commitInlineEdit();
    editing.text->setLabel(QString("line\n").repeated(80));
    editing.scene->startInlineEdit(editing.text);
    editing.view->ensureVisible(editing.text->cursorSceneRect(), 0, 0);
    QCoreApplication::processEvents();
    const QRect caret = editing.view->mapFromScene(editing.text->cursorSceneRect()).boundingRect();
    QVERIFY(viewport->rect().contains(area()));
    QVERIFY(!area().intersects(caret));
}

void TestTextToolBar::testTwoRowsOnANarrowCanvas()
{
    Editing editing;
    QVERIFY(editing.start());
    const QSize oneRow = editing.bar()->size();
    QCOMPARE(editing.button("textStyle")->y(), editing.button("textTable")->y());

    // The narrowest canvas in the main window
    editing.workspace.resize(326, 500);
    QCoreApplication::processEvents();
    QVERIFY(editing.button("textTable")->y() > editing.button("textStyle")->geometry().bottom());
    QVERIFY(editing.workspace.rect().contains(editing.bar()->geometry()));
    const auto buttons = editing.bar()->findChildren<QToolButton *>();
    for (const auto *button : buttons) {
        QVERIFY2(editing.bar()->rect().contains(button->geometry()), qPrintable(button->objectName()));
    }

    editing.workspace.resize(1100, 700);
    QCoreApplication::processEvents();
    QCOMPARE(editing.bar()->size(), oneRow);
    QCOMPARE(editing.button("textStyle")->y(), editing.button("textTable")->y());
}

void TestTextToolBar::testCanvasIgnoresClicksOnIt()
{
    Editing editing;
    QVERIFY(editing.start());
    const auto zoom = editing.view->transform();

    // Between two buttons, and over one
    for (const QPoint &place : {QPoint(2, 2), editing.button("textBold")->geometry().center()}) {
        const QPointF global = editing.bar()->mapToGlobal(place);
        QWheelEvent wheel(place, global, {}, QPoint(0, 120), Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false);
        QCoreApplication::sendEvent(editing.bar()->childAt(place) ? editing.bar()->childAt(place) : editing.bar(), &wheel);
    }
    QTest::mouseClick(editing.bar(), Qt::LeftButton, {}, {2, 2});
    QVERIFY(editing.text->isEditing());
    QCOMPARE(editing.view->transform(), zoom);
}

void TestTextToolBar::testThemeChangesWhileEditing()
{
    const auto theme = ThemeManager::theme();
    const auto restore = qScopeGuard([theme] { ThemeManager::setTheme(theme); });

    Editing editing("<p>one <span class=\"blue\">two</span></p>");
    ThemeManager::setTheme(Theme::Light);
    QVERIFY(editing.start());
    editing.type("!");
    ThemeManager::setTheme(Theme::Dark);
    QCoreApplication::processEvents();
    QVERIFY(editing.text->isEditing());
    QTest::keyClick(editing.view, Qt::Key_Z, Qt::ControlModifier);
    QCOMPARE(editing.html(), QString("<p>one <span class=\"blue\">two</span></p>"));
}
