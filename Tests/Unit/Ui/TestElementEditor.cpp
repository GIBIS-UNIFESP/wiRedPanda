// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Ui/TestElementEditor.h"

#include <algorithm>
#include <memory>

#include <QAction>
#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFile>
#include <QKeySequence>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QPixmap>
#include <QSignalSpy>
#include <QSlider>
#include <QTableWidget>
#include <QTemporaryDir>
#include <QToolButton>
#include <QTranslator>
#include <QUndoStack>
#include <QVariant>

#include "App/Element/ElementFactory.h"
#include "App/Element/IC.h"
#include "App/Element/WirelessNode.h"
#include "App/Presentation/ElementPictures.h"
#include "App/Scene/Commands.h"
#include "App/Scene/ICRegistry.h"
#include "App/Scene/Workspace.h"
#include "App/UI/ElementEditor.h"
#include "App/UI/SelectionCapabilities.h"
#include "App/Wiring/Connection.h"
#include "Tests/Common/Goldens.h"
#include "Tests/Common/ICTestHelpers.h"
#include "Tests/Common/StubFileDialogProvider.h"
#include "Tests/Common/TestUtils.h"

namespace {

// Finds the top-level QMenu shown by ElementEditor::contextMenu() and triggers the action with
// the given text. A plain action->trigger() only emits the signal -- it does not drive
// QMenuPrivate's internal close/return machinery, so QMenu::exec() itself would never unblock.
// Deliberately NOT a synthetic mouse click on the item's computed geometry: that only proves
// this code found the right action and clicked where it believes that action is -- it doesn't
// prove QMenu's own internal hit-testing (which independently resolves what's "under" a point at
// click time) agrees, so under any layout/timing skew a geometry-based click can silently
// activate an *adjacent* action instead while this helper still reports success (confirmed root
// cause of several outwardly-unrelated-looking flakes: a mistargeted click one item over from
// "Rename" never reaches renameAction()/setFocus() at all, and one item over from "Restore
// default appearance" instead opens the real (unstubbed) file-open dialog, which returns empty
// on a headless runner and silently no-ops). menu->setActiveAction() + Key_Return instead
// operates directly on the QAction* through Qt's own current-action state -- no pixel geometry,
// DPI scaling, or native hit-testing involved, so it cannot mistarget.
TestUtils::AutoDismisser dismisserForMenuAction(const QString &actionText)
{
    return TestUtils::AutoDismisser([actionText](QWidget *w) {
        auto *menu = qobject_cast<QMenu *>(w);
        if (!menu) return false;
        for (auto *action : menu->actions()) {
            if (action->text() == actionText) {
                menu->setActiveAction(action);
                QTest::keyClick(menu, Qt::Key_Return);
                return true;
            }
        }
        return false;
    });
}

// Shows `w` and makes its top-level window active, which hasFocus() needs to reflect setFocus()
// calls (mirrors TestMainWindowGui.cpp's createMW() helper). ElementEditor is normally a child
// widget (parented to its WorkSpace), and only a top-level widget is activated, so it targets
// w->window(), not w itself.
void showAndActivate(QWidget *w)
{
    QWidget *top = w->window();
    top->show();
    w->show();
    top->activateWindow();
    // Under parallel ctest execution (real CPU contention across processes), activation isn't
    // always synchronous even on the offscreen platform -- wait for it to actually land before
    // any caller relies on hasFocus() working (confirmed empirically: a fixed single
    // processEvents() call after this function was insufficient under load; this widened it to
    // an actively-polling, bounded wait instead of assuming one flush is always enough).
    TestUtils::waitFor([top] { return QApplication::activeWindow() == top; });
}

// IC::loadFile()/loadFromBlob() accepts this as real IC file content.
using ICTestHelpers::minimalPandaBytes;

// What `element` holds for the property field `kind`, as the editor's golden records it: files by name, since the
// golden's files live in a temporary directory.
QString editedValue(const Element *element, const TestUtils::PropertyKind kind)
{
    switch (kind) {
    case TestUtils::PropertyKind::Label:
        return TestUtils::snapshotQuoted(element->label());
    case TestUtils::PropertyKind::Color:
        return element->param<QString>(ParamId::Colour);
    case TestUtils::PropertyKind::Frequency:
        return TestUtils::snapshotNumber(element->param<double>(ParamId::Frequency));
    case TestUtils::PropertyKind::Delay:
        return TestUtils::snapshotNumber(element->param<double>(ParamId::Delay));
    case TestUtils::PropertyKind::AudioBox:
        return TestUtils::snapshotQuoted(QFileInfo(element->param<QString>(ParamId::AudioFile)).fileName());
    case TestUtils::PropertyKind::Trigger:
        return TestUtils::snapshotQuoted(element->trigger().toString());
    case TestUtils::PropertyKind::TruthTable:
        return "-";
    case TestUtils::PropertyKind::Appearance:
        return SnapshotAccess::pixmapIdentity(element);
    case TestUtils::PropertyKind::Volume:
        return TestUtils::snapshotNumber(element->param<double>(ParamId::Volume));
    case TestUtils::PropertyKind::WirelessModeSelector:
        return QVariant::fromValue(WirelessNode::mode(*element)).toString();
    }
    return {};
}

} // namespace

void TestElementEditor::initTestCase()
{
    // Force ElementPictures::typePicture()'s per-element-type render cache to populate for every type
    // whose icon this file's contextMenu() tests depend on (e.g. the "Change frequency" action's
    // Clock pixmap) -- a plain, side-effect-free static call, so it can't disturb anything else.
    // Confirmed via CI this cost is real and per-type (keyed by ElementType, not shared): a
    // Node-only warm-up left the first test using a Clock element to pay this cost on its own.
    ElementPictures::typePicture(ElementType::Clock);
    ElementPictures::typePicture(ElementType::InputButton);

    // Separately, force the one-time costs of the first real ElementContextMenu::exec() call in
    // this process -- Qt's lazy font-alias table population, plus the first-ever decode of the
    // menu's toolbar SVG icons (rename.svg, rotateL.svg, etc.) via the SVG image plugin -- to
    // happen here instead of inside the first contextMenu()-driven test below. A plain icon-less
    // throwaway QMenu closed immediately (an earlier version of this warm-up) did NOT reproduce
    // this: closing before a real paint pass meant nothing was actually forced, so the cost
    // landed on the first real test instead (confirmed via CI). Going through the real
    // production entry point with a real element guarantees whatever one-time costs exist get
    // paid here. Deliberately a single element/editor/workspace, constructed and torn down once:
    // an earlier attempt looped this over multiple elements to also cover the Clock icon above,
    // but two ElementEditor windows briefly taking and releasing "active window" status back to
    // back left QApplication's activation tracking in a state that broke the very first real
    // test's own showAndActivate() (confirmed via CI: re-introduced the failure this was meant to
    // fix) -- hence handling the icon-cache warm-up above as a plain function call instead.
    WorkSpace workspace;
    auto *node = ElementFactory::buildElement(ElementType::Node);
    workspace.scene()->addItem(node);
    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    node->setSelected(true);
    showAndActivate(&editor);

    TestUtils::AutoDismisser dismisser([](QWidget *w) {
        auto *menu = qobject_cast<QMenu *>(w);
        if (!menu) return false;
        // isVisible() becoming true doesn't mean a paint has actually happened yet -- closing
        // immediately (an earlier version of this warm-up) tore the menu down before the
        // windowing system ever exposed/painted it, so the font-layout and icon-decode costs
        // never actually ran here. qWaitForWindowExposed() is QTest's own mechanism for waiting
        // until a widget has really been painted at least once.
        [[maybe_unused]] const bool exposed = QTest::qWaitForWindowExposed(menu);
        menu->close();
        return true;
    });
    editor.contextMenu(QPoint(0, 0), nullptr);
}

void TestElementEditor::testCreation()
{
    WorkSpace workspace;
    ElementEditor editor(&workspace);

    // The constructor builds the full property-editor widget tree.
    QVERIFY(editor.findChild<QComboBox *>("comboBoxColor"));
    QVERIFY(editor.findChild<QComboBox *>("comboBoxInputSize"));
    QVERIFY(editor.findChild<QWidget *>("widgetAppearanceStates"));
}

void TestElementEditor::testSetScene()
{
    WorkSpace workspace;
    auto *led = ElementFactory::buildElement(ElementType::Led);
    workspace.scene()->addItem(led);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());

    // Connected: selecting an element shows the editor.
    workspace.scene()->clearSelection();
    led->setSelected(true);
    QVERIFY(!editor.isHidden());

    // Disconnected: a further scene selection change is ignored — clearing the selection
    // would hide the editor if it were still connected to the scene.
    editor.setScene(nullptr);
    workspace.scene()->clearSelection();
    QVERIFY(!editor.isHidden());
}

void TestElementEditor::testRetranslateUi()
{
    WorkSpace workspace;
    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());

    editor.retranslateUi();

    // retranslateUi() (re)applies the static widget labels.
    auto *labelColor = editor.findChild<QLabel *>("labelColor");
    QVERIFY(labelColor);
    QCOMPARE(labelColor->text(), QStringLiteral("Color:"));
}

void TestElementEditor::testSetCurrentElementsEmpty()
{
    WorkSpace workspace;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    workspace.scene()->addItem(andGate);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());

    // A non-empty selection shows the editor...
    andGate->setSelected(true);
    QVERIFY(!editor.isHidden());

    // ...and clearing the selection hides it (setCurrentElements({}) calls hide()).
    workspace.scene()->clearSelection();
    QVERIFY(editor.isHidden());
}

void TestElementEditor::testSetCurrentElementsGate()
{
    WorkSpace workspace;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    workspace.scene()->addItem(andGate);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());

    workspace.scene()->clearSelection();
    andGate->setSelected(true);

    // Selecting a gate shows the editor and enables the input-size selector (And is 2..8 inputs).
    QVERIFY(!editor.isHidden());
    auto *inputSizeCombo = editor.findChild<QComboBox *>("comboBoxInputSize");
    QVERIFY(inputSizeCombo);
    QVERIFY(inputSizeCombo->isEnabled());
}

void TestElementEditor::testSetCurrentElementsLed()
{
    WorkSpace workspace;
    auto *led = ElementFactory::buildElement(ElementType::Led);
    workspace.scene()->addItem(led);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());

    // Select LED — triggers selectionChanged, populating the appearance tile grid
    workspace.scene()->clearSelection();
    led->setSelected(true);

    auto *statesWidget = editor.findChild<QWidget *>("widgetAppearanceStates");
    QVERIFY(statesWidget);
    // The editor itself is never shown in this test, so isVisible() (which also
    // depends on ancestor/window visibility) would always be false; isHidden()
    // reflects only this widget's own explicit setVisible() flag.
    QVERIFY(!statesWidget->isHidden());

    const auto tiles = statesWidget->findChildren<QToolButton *>();
    QCOMPARE(tiles.size(), 2); // 1-input LED: Off/On

    const auto checkedCount = std::count_if(tiles.begin(), tiles.end(), [](QToolButton *tile) { return tile->isChecked(); });
    QCOMPARE(checkedCount, 1);
    QVERIFY(tiles.first()->isChecked()); // first tile selected by default
}

void TestElementEditor::testAppearanceStateTileSelection()
{
    WorkSpace workspace;
    auto *led = ElementFactory::buildElement(ElementType::Led);
    led->setInputSize(2);
    workspace.scene()->addItem(led);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());

    workspace.scene()->clearSelection();
    led->setSelected(true);

    auto *statesWidget = editor.findChild<QWidget *>("widgetAppearanceStates");
    QVERIFY(statesWidget);

    const auto tiles = statesWidget->findChildren<QToolButton *>();
    QCOMPARE(tiles.size(), 4); // 2-input LED: 4 states

    auto *secondTile = tiles.at(1);
    secondTile->click();

    QVERIFY(secondTile->isChecked());
    QVERIFY(!tiles.first()->isChecked());
    QCOMPARE(secondTile->property("appearanceStateIndex").toInt(), led->appearanceStates().at(1).first);
}

void TestElementEditor::testFillColorComboBox()
{
    WorkSpace workspace;
    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());

    editor.fillColorComboBox();

    // The dropdown holds the five LED colours; item data carries the untranslated English
    // name used internally by the colour parameter.
    auto *combo = editor.findChild<QComboBox *>("comboBoxColor");
    QVERIFY(combo);
    QCOMPARE(combo->count(), 5);
    QCOMPARE(combo->itemData(0).toString(), QStringLiteral("White"));
    QCOMPARE(combo->itemData(4).toString(), QStringLiteral("Purple"));
}

void TestElementEditor::testSelectionDoesNotPushPortSizeCommandB21()
{
    // Pre-fix the input/output combo-box rebuild in setCurrentElements ran
    // without QSignalBlocker, so the synthetic setCurrentIndex inside the
    // rebuild fired inputIndexChanged → ChangePortSizeCommand each time the
    // user selected an element. The QSignalBlocker added in B21 silences
    // the rebuild signal storm; a fresh selection must therefore leave the
    // undo stack untouched.
    WorkSpace workspace;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    workspace.scene()->addItem(andGate);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());

    auto *undoStack = workspace.scene()->undoStack();
    const int countBefore = undoStack->count();

    // Cycle selection a few times to give the combo-box rebuild several
    // chances to misfire.
    for (int i = 0; i < 3; ++i) {
        workspace.scene()->clearSelection();
        andGate->setSelected(true);
    }

    QCOMPARE(undoStack->count(), countBefore);
}

void TestElementEditor::testRenameActionFocusesAndSelectsLabelField()
{
    WorkSpace workspace;
    auto *node = ElementFactory::buildElement(ElementType::Node); // Node has hasLabel == true.
    workspace.scene()->addItem(node);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    node->setSelected(true); // enables the editor -- setFocus() is a no-op while disabled.
    showAndActivate(&editor);

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditElementLabel");
    QVERIFY(lineEdit);
    lineEdit->setText("MyLabel");

    editor.renameAction();
    QVERIFY2(TestUtils::waitFor([&] { return lineEdit->hasFocus(); }), "lineEditElementLabel must gain focus");
    QCOMPARE(lineEdit->selectedText(), QStringLiteral("MyLabel"));
}

void TestElementEditor::testChangeTriggerActionFocusesAndSelectsTriggerField()
{
    WorkSpace workspace;
    auto *button = ElementFactory::buildElement(ElementType::InputButton); // hasTrigger == true.
    workspace.scene()->addItem(button);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    button->setSelected(true); // enables the editor -- setFocus() is a no-op while disabled.
    showAndActivate(&editor);

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditTrigger");
    QVERIFY(lineEdit);
    lineEdit->setText("A");

    editor.changeTriggerAction();
    QVERIFY2(TestUtils::waitFor([&] { return lineEdit->hasFocus(); }), "lineEditTrigger must gain focus");
    QCOMPARE(lineEdit->selectedText(), QStringLiteral("A"));
}

void TestElementEditor::testContextMenuRenameActionFocusesLabelField()
{
#ifdef Q_OS_MACOS
    QSKIP("macOS's real Cocoa windowing makes dismisserForMenuAction()'s QMenu::exec()-driven context-menu tests unreliable outside the offscreen QPA platform");
#endif
    WorkSpace workspace;
    auto *node = ElementFactory::buildElement(ElementType::Node); // Node has hasLabel == true.
    workspace.scene()->addItem(node);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    node->setSelected(true);
    showAndActivate(&editor);

    auto dismisser = dismisserForMenuAction(QStringLiteral("Rename"));
    editor.contextMenu(QPoint(0, 0), nullptr);

    QVERIFY2(dismisser.dismissCount() >= 1, "the \"Rename\" action must have been found in the menu");
    // The now-closed popup may have taken over "active window" status without handing it back
    // (no real window manager under the offscreen platform to do that automatically) -- without
    // re-asserting it, setFocus() below can never surface via hasFocus() (see showAndActivate()'s
    // own comment; same mechanism, just needed again after the popup closes this time).
    showAndActivate(&editor);
    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditElementLabel");
    QVERIFY(lineEdit);
    QVERIFY2(TestUtils::waitFor([&] { return lineEdit->hasFocus(); }), "lineEditElementLabel must gain focus");
}

void TestElementEditor::testContextMenuTriggerActionFocusesTriggerField()
{
#ifdef Q_OS_MACOS
    QSKIP("macOS's real Cocoa windowing makes dismisserForMenuAction()'s QMenu::exec()-driven context-menu tests unreliable outside the offscreen QPA platform");
#endif
    WorkSpace workspace;
    auto *button = ElementFactory::buildElement(ElementType::InputButton);
    workspace.scene()->addItem(button);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    button->setSelected(true);
    showAndActivate(&editor);

    auto dismisser = dismisserForMenuAction(QStringLiteral("Change trigger"));
    editor.contextMenu(QPoint(0, 0), nullptr);

    QVERIFY2(dismisser.dismissCount() >= 1, "the \"Change trigger\" action must have been found in the menu");
    showAndActivate(&editor); // re-assert activation lost to the now-closed popup -- see above
    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditTrigger");
    QVERIFY(lineEdit);
    QVERIFY2(TestUtils::waitFor([&] { return lineEdit->hasFocus(); }), "lineEditTrigger must gain focus");
}

void TestElementEditor::testContextMenuFrequencyActionFocusesSpinBox()
{
#ifdef Q_OS_MACOS
    QSKIP("macOS's real Cocoa windowing makes dismisserForMenuAction()'s QMenu::exec()-driven context-menu tests unreliable outside the offscreen QPA platform");
#endif
    WorkSpace workspace;
    auto *clock = ElementFactory::buildElement(ElementType::Clock);
    workspace.scene()->addItem(clock);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    clock->setSelected(true);
    showAndActivate(&editor);

    auto dismisser = dismisserForMenuAction(QStringLiteral("Change frequency"));
    editor.contextMenu(QPoint(0, 0), nullptr);

    QVERIFY2(dismisser.dismissCount() >= 1, "the \"Change frequency\" action must have been found in the menu");
    showAndActivate(&editor); // re-assert activation lost to the now-closed popup -- see above
    auto *spinBox = editor.findChild<QDoubleSpinBox *>("doubleSpinBoxFrequency");
    QVERIFY(spinBox);
    QVERIFY2(TestUtils::waitFor([&] { return spinBox->hasFocus(); }), "doubleSpinBoxFrequency must gain focus");
}

void TestElementEditor::testContextMenuAppearanceRevertSetsDefaultAppearance()
{
#ifdef Q_OS_MACOS
    QSKIP("macOS's real Cocoa windowing makes dismisserForMenuAction()'s QMenu::exec()-driven context-menu tests unreliable outside the offscreen QPA platform");
#endif
    WorkSpace workspace;
    auto *andGate = ElementFactory::buildElement(ElementType::And); // And has canChangeAppearance == true.
    workspace.scene()->addItem(andGate);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    andGate->setSelected(true);

    // A custom appearance is active so the revert has a real transition to make.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString imagePath = dir.filePath("custom.png");
    QPixmap image(4, 4);
    image.fill(Qt::red);
    QVERIFY(image.save(imagePath, "PNG"));
    andGate->setAppearance(false, imagePath);
    QCOMPARE(andGate->externalFiles(), QStringList{imagePath});

    auto dismisser = dismisserForMenuAction(QStringLiteral("Restore default appearance"));
    editor.contextMenu(QPoint(0, 0), nullptr);

    QVERIFY2(dismisser.dismissCount() >= 1, "the \"Restore default appearance\" action must have been found in the menu");
    QVERIFY(andGate->externalFiles().isEmpty());
}

void TestElementEditor::testContextMenuEditSubcircuitEmitsForEmbeddedIC()
{
#ifdef Q_OS_MACOS
    QSKIP("macOS's real Cocoa windowing makes dismisserForMenuAction()'s QMenu::exec()-driven context-menu tests unreliable outside the offscreen QPA platform");
#endif
    WorkSpace workspace;
    auto *ic = new IC();
    workspace.scene()->addItem(ic);
    ICTestHelpers::embedIC(ic, minimalPandaBytes(), QStringLiteral("myBlob"),
                            workspace.scene()->contextDir(), workspace.scene()->icRegistry());

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    ic->setSelected(true);

    QSignalSpy spy(&editor, &ElementEditor::editSubcircuitRequested);

    auto dismisser = dismisserForMenuAction(QStringLiteral("Edit sub-circuit"));
    editor.contextMenu(QPoint(0, 0), nullptr);

    QCOMPARE(spy.count(), 1);
    QCOMPARE(spy.at(0).at(0).toString(), QStringLiteral("myBlob"));
    QCOMPARE(spy.at(0).at(1).toInt(), ic->id());
}

void TestElementEditor::testContextMenuEmbedSubcircuitEmitsForFileBackedIC()
{
#ifdef Q_OS_MACOS
    QSKIP("macOS's real Cocoa windowing makes dismisserForMenuAction()'s QMenu::exec()-driven context-menu tests unreliable outside the offscreen QPA platform");
#endif
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString icPath = dir.filePath("sub.panda");
    QFile icFile(icPath);
    QVERIFY(icFile.open(QIODevice::WriteOnly));
    icFile.write(minimalPandaBytes());
    icFile.close();

    WorkSpace workspace;
    auto *ic = new IC();
    workspace.scene()->addItem(ic);
    ic->loadFile(icPath, dir.path());
    QVERIFY(!ic->isEmbedded());

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    ic->setSelected(true);

    {
        QSignalSpy spy(&editor, &ElementEditor::embedSubcircuitRequested);
        auto dismisser = dismisserForMenuAction(QStringLiteral("Embed sub-circuit"));
        editor.contextMenu(QPoint(0, 0), nullptr);
        QCOMPARE(spy.count(), 1);
    }

    // A file-backed (non-embedded) IC's "Edit sub-circuit" action opens the backing file
    // directly (elementType() == IC branch), unlike the embedded-blob path exercised by
    // testContextMenuEditSubcircuitEmitsForEmbeddedIC().
    {
        QSignalSpy spy(&editor, &ElementEditor::openSubcircuitFileRequested);
        auto dismisser = dismisserForMenuAction(QStringLiteral("Edit sub-circuit"));
        editor.contextMenu(QPoint(0, 0), nullptr);
        QCOMPARE(spy.count(), 1);
        QCOMPARE(spy.at(0).at(0).toString(), ic->file());
    }
}

void TestElementEditor::testContextMenuExtractToFileEmitsForEmbeddedIC()
{
#ifdef Q_OS_MACOS
    QSKIP("macOS's real Cocoa windowing makes dismisserForMenuAction()'s QMenu::exec()-driven context-menu tests unreliable outside the offscreen QPA platform");
#endif
    WorkSpace workspace;
    auto *ic = new IC();
    workspace.scene()->addItem(ic);
    ICTestHelpers::embedIC(ic, minimalPandaBytes(), QStringLiteral("myBlob"),
                            workspace.scene()->contextDir(), workspace.scene()->icRegistry());

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    ic->setSelected(true);

    QSignalSpy spy(&editor, &ElementEditor::extractToFileRequested);

    auto dismisser = dismisserForMenuAction(QStringLiteral("Extract to file"));
    editor.contextMenu(QPoint(0, 0), nullptr);

    QCOMPARE(spy.count(), 1);
}

void TestElementEditor::testUpdateElementAppearanceCancelledDialogIsNoOp()
{
    WorkSpace workspace;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    workspace.scene()->addItem(andGate);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    andGate->setSelected(true);

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.openResult = QString();
    const int commands = workspace.scene()->undoStack()->count();

    editor.updateElementAppearance();

    QCOMPARE(dialogStub.stub.openCallCount, 1);
    QCOMPARE(workspace.scene()->undoStack()->count(), commands);
    QVERIFY(andGate->externalFiles().isEmpty());
}

void TestElementEditor::testUpdateElementAppearanceViaTileGridUpdatesSelectedStateOnly()
{
    WorkSpace workspace;
    auto *led = ElementFactory::buildElement(ElementType::Led);
    led->setInputSize(2); // 4 appearance states
    workspace.scene()->addItem(led);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    led->setSelected(true);
    // updateElementAppearance()'s tile-grid branch checks widgetAppearanceStates->isVisible(),
    // which (unlike isHidden()) requires the whole ancestor chain to actually be shown.
    showAndActivate(&editor);

    auto *statesWidget = editor.findChild<QWidget *>("widgetAppearanceStates");
    QVERIFY(statesWidget);
    QVERIFY(statesWidget->isVisible());
    const auto tiles = statesWidget->findChildren<QToolButton *>();
    QCOMPARE(tiles.size(), 4);
    tiles.at(1)->click(); // select a state other than the default (index 0)
    QVERIFY(tiles.at(1)->isChecked());

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString imagePath = dir.filePath("custom.png");
    QPixmap image(4, 4);
    image.fill(Qt::red);
    QVERIFY(image.save(imagePath, "PNG"));

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.openResult = imagePath;

    auto *undoStack = workspace.scene()->undoStack();
    const int countBefore = undoStack->count();

    editor.updateElementAppearance();

    // The tile-grid path applies via setAppearanceAt() + an UpdateCommand per element,
    // distinct from the fallback path's applyAppearance().
    QCOMPARE(undoStack->count(), countBefore + 1);
    QVERIFY(tiles.at(1)->isChecked());
}

void TestElementEditor::testUpdateElementAppearanceFallbackAppliesToAllSelected()
{
    WorkSpace workspace;
    auto *andGate = ElementFactory::buildElement(ElementType::And); // single-state: no appearance-states tile grid.
    workspace.scene()->addItem(andGate);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    andGate->setSelected(true);

    auto *statesWidget = editor.findChild<QWidget *>("widgetAppearanceStates");
    QVERIFY(statesWidget);
    QVERIFY(statesWidget->isHidden());

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString imagePath = dir.filePath("custom.png");
    QPixmap image(4, 4);
    image.fill(Qt::red);
    QVERIFY(image.save(imagePath, "PNG"));

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.openResult = imagePath;

    auto *undoStack = workspace.scene()->undoStack();
    const int countBefore = undoStack->count();

    editor.updateElementAppearance();

    QCOMPARE(andGate->externalFiles(), QStringList{imagePath});
    QCOMPARE(undoStack->count(), countBefore + 1); // applyAppearance() pushed an UpdateCommand
}

void TestElementEditor::testTileGridHiddenForAMultiSelectionOfMultiStateElements()
{
    // The tile grid shows only for one selected element. With two multi-state elements selected it is hidden, so
    // updateElementAppearance() takes the fallback path: one step over both.
    WorkSpace workspace;
    auto *led1 = ElementFactory::buildElement(ElementType::Led);
    auto *led2 = ElementFactory::buildElement(ElementType::Led);
    led1->setInputSize(2); // 4 appearance states each
    led2->setInputSize(2);
    workspace.scene()->addItem(led1);
    workspace.scene()->addItem(led2);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    led1->setSelected(true);
    showAndActivate(&editor);

    auto *statesWidget = editor.findChild<QWidget *>("widgetAppearanceStates");
    QVERIFY(statesWidget);
    QVERIFY(statesWidget->isVisible());

    led2->setSelected(true);
    QVERIFY(statesWidget->isHidden());

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString imagePath = dir.filePath("custom.png");
    QPixmap image(4, 4);
    image.fill(Qt::red);
    QVERIFY(image.save(imagePath, "PNG"));

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.openResult = imagePath;

    auto *undoStack = workspace.scene()->undoStack();
    const int commands = undoStack->count();
    editor.updateElementAppearance();
    QCOMPARE(undoStack->count(), commands + 1);
    QCOMPARE(led1->externalFiles(), QStringList{imagePath});
    QCOMPARE(led2->externalFiles(), QStringList{imagePath});

    // Back to one element: the grid shows again
    workspace.scene()->clearSelection();
    led1->setSelected(true);
    QVERIFY(statesWidget->isVisible());
}

void TestElementEditor::testPickingAPictureThatDoesNotLoadChangesNothing()
{
    // A picked file that does not decode is reported, and neither the element nor the undo stack changes
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString imagePath = dir.filePath("broken.png");
    QFile broken(imagePath);
    QVERIFY(broken.open(QIODevice::WriteOnly));
    broken.write("this is not a valid image file at all");
    broken.close();

    WorkSpace workspace;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    workspace.scene()->addItem(andGate);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    andGate->setSelected(true);

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.openResult = imagePath;
    auto *undoStack = workspace.scene()->undoStack();
    const int countBefore = undoStack->count();

    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    editor.updateElementAppearance();

    QCOMPARE(dismisser.dismissCount(), 1);
    QVERIFY(andGate->externalFiles().isEmpty());
    QCOMPARE(undoStack->count(), countBefore);
}

void TestElementEditor::testPickingAPictureThatDoesNotLoadForAStateChangesNothing()
{
    // The same through the appearance states' grid, which sets one state's picture
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString imagePath = dir.filePath("broken.png");
    QFile broken(imagePath);
    QVERIFY(broken.open(QIODevice::WriteOnly));
    broken.write("this is not a valid image file at all");
    broken.close();

    WorkSpace workspace;
    auto *led = ElementFactory::buildElement(ElementType::Led);
    workspace.scene()->addItem(led);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    led->setSelected(true);
    showAndActivate(&editor);

    auto *statesWidget = editor.findChild<QWidget *>("widgetAppearanceStates");
    QVERIFY(statesWidget);
    QVERIFY(statesWidget->isVisible());
    const auto tiles = statesWidget->findChildren<QToolButton *>();
    QVERIFY(tiles.size() > 1);
    tiles.at(1)->click();

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.openResult = imagePath;
    auto *undoStack = workspace.scene()->undoStack();
    const int countBefore = undoStack->count();

    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    editor.updateElementAppearance();

    QCOMPARE(dismisser.dismissCount(), 1);
    QVERIFY(led->externalFiles().isEmpty());
    QCOMPARE(undoStack->count(), countBefore);
}

void TestElementEditor::testApplyCapabilitiesMixedWirelessModeShowsPlaceholder()
{
    WorkSpace workspace;
    auto *node1 = ElementFactory::buildElement(ElementType::Node);
    auto *node2 = ElementFactory::buildElement(ElementType::Node);
    workspace.scene()->addItem(node1);
    workspace.scene()->addItem(node2);
    WirelessNode::setMode(*node1, WirelessMode::Tx);
    WirelessNode::setMode(*node2, WirelessMode::Rx);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    node1->setSelected(true);
    node2->setSelected(true);

    auto *combo = editor.findChild<QComboBox *>("comboBoxWirelessMode");
    QVERIFY(combo);
    // Mixed modes across the selection: prepareCombo() must select the placeholder text
    // rather than either node's own mode.
    QCOMPARE(combo->currentText(), editor.m_manyWirelessModes);
}

void TestElementEditor::testApplyCapabilitiesMixedFrequencyShowsPlaceholder()
{
    WorkSpace workspace;
    auto *clock1 = ElementFactory::buildElement(ElementType::Clock);
    auto *clock2 = ElementFactory::buildElement(ElementType::Clock);
    clock1->setParam(ParamId::Frequency, 1.0);
    clock2->setParam(ParamId::Frequency, 5.0);
    workspace.scene()->addItem(clock1);
    workspace.scene()->addItem(clock2);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    clock1->setSelected(true);
    clock2->setSelected(true);

    auto *spinBox = editor.findChild<QDoubleSpinBox *>("doubleSpinBoxFrequency");
    QVERIFY(spinBox);
    QCOMPARE(spinBox->value(), 0.0);
    QCOMPARE(spinBox->specialValueText(), editor.m_manyFreq);
}

void TestElementEditor::testApplyCapabilitiesMuxShowsDataInputOptions()
{
    WorkSpace workspace;
    auto *mux = ElementFactory::buildElement(ElementType::Mux);
    workspace.scene()->addItem(mux);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    mux->setSelected(true);

    auto *combo = editor.findChild<QComboBox *>("comboBoxInputSize");
    QVERIFY(combo);
    QVERIFY(combo->count() > 0);

    // Mux's item text is the data-input count (2..8); item data is the total port count
    // (data inputs + select lines). The generic branch always keeps text == data, so
    // finding a divergent item proves the Mux-specific branch built this list.
    bool foundDivergentItem = false;
    for (int i = 0; i < combo->count(); ++i) {
        if (combo->itemText(i).toInt() != combo->itemData(i).toInt()) {
            foundDivergentItem = true;
            break;
        }
    }
    QVERIFY2(foundDivergentItem, "Mux's displayed data-input count must differ from its stored total port count");
}

void TestElementEditor::testApplyCapabilitiesDemuxShowsOutputOptions()
{
    WorkSpace workspace;
    auto *demux = ElementFactory::buildElement(ElementType::Demux);
    workspace.scene()->addItem(demux);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    demux->setSelected(true);

    auto *combo = editor.findChild<QComboBox *>("comboBoxOutputSize");
    QVERIFY(combo);
    // Demux offers every value in [minOutputSize, maxOutputSize] (2..8), including "5" —
    // a value the generic curated list ({2,3,4,6,8,10,12,16}) never offers.
    QVERIFY(combo->findText("5") >= 0);
}

void TestElementEditor::testApplyCapabilitiesGenericMultiOutputShowsCuratedOptions()
{
    WorkSpace workspace;
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary); // multi-output (2..16), not Demux/Mux.
    workspace.scene()->addItem(rotary);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    rotary->setSelected(true);

    auto *combo = editor.findChild<QComboBox *>("comboBoxOutputSize");
    QVERIFY(combo);

    QStringList texts;
    for (int i = 0; i < combo->count(); ++i) {
        texts << combo->itemText(i);
    }
    // The curated bus-width list, not every value in [min, max] (which would include "5", "7"...).
    QCOMPARE(texts, QStringList({"2", "3", "4", "6", "8", "10", "12", "16"}));
}

void TestElementEditor::testApplyCapabilitiesMixedLockStateShowsPartiallyChecked()
{
    WorkSpace workspace;
    auto *switch1 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *switch2 = ElementFactory::buildElement(ElementType::InputSwitch);
    workspace.scene()->addItem(switch1);
    workspace.scene()->addItem(switch2);
    switch1->setLocked(true);
    switch2->setLocked(false);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    switch1->setSelected(true);
    switch2->setSelected(true);

    auto *checkbox = editor.findChild<QCheckBox *>("checkBoxLocked");
    QVERIFY(checkbox);
    QCOMPARE(checkbox->checkState(), Qt::PartiallyChecked);
}

void TestElementEditor::testLockCheckBoxTogglesAfterMixedSelection()
{
    WorkSpace workspace;
    auto *switch1 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *switch2 = ElementFactory::buildElement(ElementType::InputSwitch);
    workspace.scene()->addItem(switch1);
    workspace.scene()->addItem(switch2);
    switch1->setLocked(true);
    switch2->setLocked(false);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    switch1->setSelected(true);
    switch2->setSelected(true);

    auto *checkbox = editor.findChild<QCheckBox *>("checkBoxLocked");
    QVERIFY(checkbox);
    QCOMPARE(checkbox->checkState(), Qt::PartiallyChecked);

    // Only the unlocked switch is selected now: the box must show its state and cycle between the two states
    workspace.scene()->clearSelection();
    switch2->setSelected(true);
    QCOMPARE(checkbox->checkState(), Qt::Unchecked);
    QVERIFY(!checkbox->isTristate());

    checkbox->click();
    QVERIFY(switch2->isLocked());
    QCOMPARE(checkbox->checkState(), Qt::Checked);

    checkbox->click();
    QVERIFY(!switch2->isLocked());
    QCOMPARE(checkbox->checkState(), Qt::Unchecked);
}

void TestElementEditor::testLockCheckBoxOnMixedSelectionLocksAllThenUnlocksAll()
{
    WorkSpace workspace;
    auto *switch1 = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *switch2 = ElementFactory::buildElement(ElementType::InputSwitch);
    workspace.scene()->addItem(switch1);
    workspace.scene()->addItem(switch2);
    switch1->setLocked(true);
    switch2->setLocked(false);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    switch1->setSelected(true);
    switch2->setSelected(true);

    auto *checkbox = editor.findChild<QCheckBox *>("checkBoxLocked");
    QVERIFY(checkbox);
    QCOMPARE(checkbox->checkState(), Qt::PartiallyChecked);

    // A click on the mixed box locks every input and leaves the box in the locked state, not in the mixed one
    checkbox->click();
    QVERIFY(switch1->isLocked());
    QVERIFY(switch2->isLocked());
    QCOMPARE(checkbox->checkState(), Qt::Checked);
    QVERIFY(!checkbox->isTristate());

    checkbox->click();
    QVERIFY(!switch1->isLocked());
    QVERIFY(!switch2->isLocked());
    QCOMPARE(checkbox->checkState(), Qt::Unchecked);

    // The third click locks every input again: the box never falls back to the mixed state
    checkbox->click();
    QVERIFY(switch1->isLocked());
    QVERIFY(switch2->isLocked());
    QCOMPARE(checkbox->checkState(), Qt::Checked);
}

void TestElementEditor::testApplyVolumeProperty()
{
    WorkSpace workspace;
    auto *audiobox = ElementFactory::buildElement(ElementType::AudioBox);
    workspace.scene()->addItem(audiobox);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    audiobox->setSelected(true);

    auto *slider = editor.findChild<QSlider *>("sliderVolume");
    QVERIFY(slider);
    QVERIFY(slider->value() != 80);

    slider->setValue(80);

    // The slider's percentage, exactly
    QCOMPARE(audiobox->param<double>(ParamId::Volume), 0.8);
}

void TestElementEditor::testVolumeShownAsNearestPercent()
{
    WorkSpace workspace;
    auto *audiobox = ElementFactory::buildElement(ElementType::AudioBox);
    workspace.scene()->addItem(audiobox);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    auto *slider = editor.findChild<QSlider *>("sliderVolume");
    QVERIFY(slider);

    // A volume of k / 100 times 100 lands just below k for some k (0.53 and 0.59 in float arithmetic, 0.35 among many
    // more in x87's extended precision), which truncation would show as k - 1: as a double, and as the float an older
    // file holds.
    for (int percent = 0; percent <= 100; ++percent) {
        workspace.scene()->clearSelection();
        audiobox->setParam(ParamId::Volume, percent / 100.0);
        audiobox->setSelected(true);
        QCOMPARE(slider->value(), percent);
        workspace.scene()->clearSelection();
        audiobox->setParam(ParamId::Volume, static_cast<double>(static_cast<float>(percent) / 100.0f));
        audiobox->setSelected(true);
        QCOMPARE(slider->value(), percent);
    }
}

void TestElementEditor::testApplyWirelessModeChangeSeversExistingConnection()
{
    WorkSpace workspace;
    CircuitBuilder builder(workspace.scene());
    auto *node = ElementFactory::buildElement(ElementType::Node);
    auto *sink = ElementFactory::buildElement(ElementType::And);
    builder.add(node, sink);
    auto *conn = builder.connect(node, 0, sink, 0);
    QVERIFY(conn);
    QVERIFY(workspace.scene()->items().contains(conn));

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    node->setSelected(true);

    auto *combo = editor.findChild<QComboBox *>("comboBoxWirelessMode");
    QVERIFY(combo);
    combo->setCurrentIndex(static_cast<int>(WirelessMode::Tx)); // fires wirelessModeChanged()

    QCOMPARE(WirelessNode::mode(*node), WirelessMode::Tx);
    // WirelessNode::setMode() hides the port but doesn't delete the connection itself; wirelessModeChanged()'s
    // wireless-disconnect loop + DeleteItemsCommand macro must have removed it from the scene.
    QVERIFY(!workspace.scene()->items().contains(conn));

    // The mode and the wire it severed are one undo step
    workspace.scene()->undoStack()->undo();
    QCOMPARE(WirelessNode::mode(*node), WirelessMode::None);
    QCOMPARE(TestUtils::sceneConnections(workspace.scene()).size(), 1);
}

namespace {

/// Answers for two of the editor's multi-selection placeholders and the truth table's title, as a language's installed
/// catalog does; every other string keeps its source text.
class GermanEditorStrings : public QTranslator
{
public:
    bool isEmpty() const override { return false; }

    QString translate(const char *, const char *sourceText, const char * = nullptr, int = -1) const override
    {
        const QString source = QString::fromUtf8(sourceText);
        if (source == "<Many labels>") {
            return "<Viele Etiketten>";
        }
        if (source == "<Many modes>") {
            return "<Viele Modi>";
        }
        if (source == "Truth Table") {
            return "Wahrheitstabelle";
        }
        return {};
    }
};

} // namespace

void TestElementEditor::testPlaceholdersFollowALanguageChange()
{
    // Two nodes with different labels and modes show the placeholders, which a language change must set again
    WorkSpace workspace;
    auto *first = ElementFactory::buildElement(ElementType::Node);
    first->setLabel("a");
    workspace.scene()->addItem(first);
    auto *second = ElementFactory::buildElement(ElementType::Node);
    second->setLabel("b");
    WirelessNode::setMode(*second, WirelessMode::Rx);
    workspace.scene()->addItem(second);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    first->setSelected(true);
    second->setSelected(true);

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditElementLabel");
    auto *combo = editor.findChild<QComboBox *>("comboBoxWirelessMode");
    QVERIFY(lineEdit && combo);
    QCOMPARE(lineEdit->text(), QString("<Many labels>"));
    QCOMPARE(combo->currentText(), QString("<Many modes>"));

    GermanEditorStrings german;
    QCoreApplication::installTranslator(&german);
    editor.retranslateUi();
    QCoreApplication::removeTranslator(&german);

    QCOMPARE(lineEdit->text(), QString("<Viele Etiketten>"));
    QCOMPARE(combo->currentText(), QString("<Viele Modi>"));
    QCOMPARE(editor.m_tableBox->windowTitle(), QString("Wahrheitstabelle"));

    // The change is no edit, and the old language's placeholder is not left among the modes to pick
    QCOMPARE(workspace.scene()->undoStack()->count(), 0);
    QCOMPARE(WirelessNode::mode(*first), WirelessMode::None);
    QCOMPARE(WirelessNode::mode(*second), WirelessMode::Rx);
    second->setSelected(false);
    QCOMPARE(combo->count(), 3);
}

void TestElementEditor::testRefusesALabelAnotherTxHas()
{
    WorkSpace workspace;
    auto *first = ElementFactory::buildElement(ElementType::Node);
    WirelessNode::setMode(*first, WirelessMode::Tx);
    first->setLabel("x");
    workspace.scene()->addItem(first);
    auto *second = ElementFactory::buildElement(ElementType::Node);
    WirelessNode::setMode(*second, WirelessMode::Tx);
    second->setLabel("y");
    workspace.scene()->addItem(second);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    second->setSelected(true);
    const int commands = workspace.scene()->undoStack()->count();

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditElementLabel");
    QVERIFY(lineEdit);
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    lineEdit->setText("x");
    QTest::keyClick(lineEdit, Qt::Key_Return);

    QCOMPARE(dismisser.dismissCount(), 1);
    QCOMPARE(second->label(), QString("y"));
    QCOMPARE(workspace.scene()->undoStack()->count(), commands);
}

void TestElementEditor::testRefusesTwoSelectedNodesBecomingOneTxChannel()
{
    // Neither node is a Tx yet, so no Tx in the scene has the label: the two would be the first to share it
    WorkSpace workspace;
    auto *first = ElementFactory::buildElement(ElementType::Node);
    auto *second = ElementFactory::buildElement(ElementType::Node);
    first->setLabel("z");
    second->setLabel("z");
    workspace.scene()->addItem(first);
    workspace.scene()->addItem(second);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    first->setSelected(true);
    second->setSelected(true);
    const int commands = workspace.scene()->undoStack()->count();

    auto *combo = editor.findChild<QComboBox *>("comboBoxWirelessMode");
    QVERIFY(combo);
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    combo->setCurrentIndex(static_cast<int>(WirelessMode::Tx));

    QCOMPARE(dismisser.dismissCount(), 1);
    QCOMPARE(WirelessNode::mode(*first), WirelessMode::None);
    QCOMPARE(WirelessNode::mode(*second), WirelessMode::None);
    QCOMPARE(workspace.scene()->undoStack()->count(), commands);
}

void TestElementEditor::testRefusesALabelAnotherTxHasWithANonNodeSelected()
{
    // A switch selected with the Tx hides the wireless field, but the label, which both take, still names the Tx's
    // channel
    WorkSpace workspace;
    auto *first = ElementFactory::buildElement(ElementType::Node);
    WirelessNode::setMode(*first, WirelessMode::Tx);
    first->setLabel("x");
    workspace.scene()->addItem(first);
    auto *second = ElementFactory::buildElement(ElementType::Node);
    WirelessNode::setMode(*second, WirelessMode::Tx);
    second->setLabel("y");
    workspace.scene()->addItem(second);
    auto *inputSwitch = ElementFactory::buildElement(ElementType::InputSwitch);
    workspace.scene()->addItem(inputSwitch);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    second->setSelected(true);
    inputSwitch->setSelected(true);
    const int commands = workspace.scene()->undoStack()->count();

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditElementLabel");
    QVERIFY(lineEdit);
    QVERIFY(lineEdit->isEnabled());
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    lineEdit->setText("x");
    QTest::keyClick(lineEdit, Qt::Key_Return);

    QCOMPARE(dismisser.dismissCount(), 1);
    QCOMPARE(second->label(), QString("y"));
    QCOMPARE(inputSwitch->label(), QString());
    QCOMPARE(workspace.scene()->undoStack()->count(), commands);
}

void TestElementEditor::testTypingPastAnotherTxsLabelDoesNotWarn()
{
    // "ab" is typed one key at a time and passes through "a", another Tx's channel, on the way
    WorkSpace workspace;
    auto *first = ElementFactory::buildElement(ElementType::Node);
    WirelessNode::setMode(*first, WirelessMode::Tx);
    first->setLabel("a");
    workspace.scene()->addItem(first);
    auto *second = ElementFactory::buildElement(ElementType::Node);
    WirelessNode::setMode(*second, WirelessMode::Tx);
    second->setLabel("y");
    workspace.scene()->addItem(second);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    second->setSelected(true);

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditElementLabel");
    QVERIFY(lineEdit);
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    lineEdit->selectAll();
    QTest::keyClicks(lineEdit, "ab");

    QCOMPARE(dismisser.dismissCount(), 0);
    QCOMPARE(second->label(), QString("ab"));
}

void TestElementEditor::testLeavingTheFieldOnAnotherTxsLabelWarnsAndRestoresIt()
{
    // The field is left on another Tx's channel: one warning, the label stays, and the field shows it again
    WorkSpace workspace;
    auto *first = ElementFactory::buildElement(ElementType::Node);
    WirelessNode::setMode(*first, WirelessMode::Tx);
    first->setLabel("a");
    workspace.scene()->addItem(first);
    auto *second = ElementFactory::buildElement(ElementType::Node);
    WirelessNode::setMode(*second, WirelessMode::Tx);
    second->setLabel("y");
    workspace.scene()->addItem(second);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    second->setSelected(true);
    const int commands = workspace.scene()->undoStack()->count();

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditElementLabel");
    QVERIFY(lineEdit);
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    lineEdit->selectAll();
    QTest::keyClicks(lineEdit, "a");
    QTest::keyClick(lineEdit, Qt::Key_Return);

    QCOMPARE(dismisser.dismissCount(), 1);
    QCOMPARE(second->label(), QString("y"));
    QCOMPARE(lineEdit->text(), QString("y"));
    QCOMPARE(workspace.scene()->undoStack()->count(), commands);
}

void TestElementEditor::testARefusedTxLabelTakesBackWhatWasTypedBeforeIt()
{
    // "bus1" is another Tx's channel: "b", "bu" and "bus" were set on the way to it, and leaving the field on the refused
    // label puts back each node's own label, with no undo step left
    WorkSpace workspace;
    auto *scene = workspace.scene();
    const auto addNode = [scene](const QString &label, const WirelessMode mode) {
        auto *node = ElementFactory::buildElement(ElementType::Node);
        WirelessNode::setMode(*node, mode);
        node->setLabel(label);
        scene->addItem(node);
        return node;
    };
    addNode("bus1", WirelessMode::Tx);
    auto *second = addNode("y", WirelessMode::Tx);
    auto *third = addNode("z", WirelessMode::Rx);

    ElementEditor editor(&workspace);
    editor.setScene(scene);
    scene->clearSelection();
    second->setSelected(true);
    third->setSelected(true);
    const int commands = scene->undoStack()->count();

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditElementLabel");
    QVERIFY(lineEdit);
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    lineEdit->selectAll();
    QTest::keyClicks(lineEdit, "bus");
    QCOMPARE(second->label(), QString("bus"));
    QTest::keyClicks(lineEdit, "1");
    QTest::keyClick(lineEdit, Qt::Key_Return);

    QCOMPARE(dismisser.dismissCount(), 1);
    QCOMPARE(second->label(), QString("y"));
    QCOMPARE(third->label(), QString("z"));
    QCOMPARE(scene->undoStack()->count(), commands);

    // The next label typed is a step of its own, undone to the label before it
    lineEdit->selectAll();
    QTest::keyClicks(lineEdit, "ok");
    QTest::keyClick(lineEdit, Qt::Key_Return);
    QCOMPARE(second->label(), QString("ok"));
    scene->undoStack()->undo();
    QCOMPARE(second->label(), QString("y"));
    QCOMPARE(third->label(), QString("z"));
}

void TestElementEditor::testARefusedTxLabelTakesBackALabelTwoTxNodesShared()
{
    // Two Tx nodes share "dup", as a file or a paste may leave them: a refused label puts back the shared one, which is
    // no edit to refuse, with no undo step left
    WorkSpace workspace;
    auto *scene = workspace.scene();
    const auto addTx = [scene](const QString &label) {
        auto *node = ElementFactory::buildElement(ElementType::Node);
        WirelessNode::setMode(*node, WirelessMode::Tx);
        node->setLabel(label);
        scene->addItem(node);
        return node;
    };
    addTx("bus");
    addTx("dup");
    auto *second = addTx("dup");

    ElementEditor editor(&workspace);
    editor.setScene(scene);
    scene->clearSelection();
    second->setSelected(true);
    const int commands = scene->undoStack()->count();

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditElementLabel");
    QVERIFY(lineEdit);
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    lineEdit->selectAll();
    QTest::keyClicks(lineEdit, "bu");
    QCOMPARE(second->label(), QString("bu"));
    QTest::keyClicks(lineEdit, "s");
    QTest::keyClick(lineEdit, Qt::Key_Return);

    QCOMPARE(dismisser.dismissCount(), 1);
    QCOMPARE(second->label(), QString("dup"));
    QCOMPARE(scene->undoStack()->count(), commands);
}

void TestElementEditor::testTabLeavingARefusedTxLabelWarns()
{
    // Tab moves the selection to the other element while the label field keeps the focus, so no editingFinished comes;
    // the refused label must still warn when the field is left this way
    WorkSpace workspace;
    auto *first = ElementFactory::buildElement(ElementType::Node);
    WirelessNode::setMode(*first, WirelessMode::Tx);
    first->setLabel("x");
    workspace.scene()->addItem(first);
    auto *second = ElementFactory::buildElement(ElementType::Node);
    WirelessNode::setMode(*second, WirelessMode::Tx);
    second->setLabel("y");
    second->setPos(0, 200);
    workspace.scene()->addItem(second);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    second->setSelected(true);

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditElementLabel");
    QVERIFY(lineEdit);
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    lineEdit->setText("x");
    const int warningsWhileTyping = dismisser.dismissCount();
    QTest::keyClick(lineEdit, Qt::Key_Tab);

    QCOMPARE(warningsWhileTyping, 0);
    QCOMPARE(dismisser.dismissCount(), 1);
    QCOMPARE(second->label(), QString("y"));
    QCOMPARE(first->label(), QString("x"));
    QVERIFY(first->isSelected());
}

void TestElementEditor::testLeavingTheFieldOnASharedLabelDoesNotWarn()
{
    // Two Tx nodes already share a label, as a file or a paste may leave them: leaving the field unedited is no edit
    WorkSpace workspace;
    auto *first = ElementFactory::buildElement(ElementType::Node);
    WirelessNode::setMode(*first, WirelessMode::Tx);
    first->setLabel("dup");
    workspace.scene()->addItem(first);
    auto *second = ElementFactory::buildElement(ElementType::Node);
    WirelessNode::setMode(*second, WirelessMode::Tx);
    second->setLabel("dup");
    workspace.scene()->addItem(second);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    second->setSelected(true);

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditElementLabel");
    QVERIFY(lineEdit);
    QCOMPARE(lineEdit->text(), QString("dup"));
    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    QTest::keyClick(lineEdit, Qt::Key_Return);

    QCOMPARE(dismisser.dismissCount(), 0);
    QCOMPARE(second->label(), QString("dup"));
}

void TestElementEditor::testBlobNameEditingFinishedIgnoresUnchangedOrEmpty()
{
    WorkSpace workspace;
    auto *ic = new IC();
    workspace.scene()->addItem(ic);
    ICTestHelpers::embedIC(ic, minimalPandaBytes(), QStringLiteral("myBlob"),
                            workspace.scene()->contextDir(), workspace.scene()->icRegistry());

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    ic->setSelected(true);

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditBlobName");
    QVERIFY(lineEdit);
    QCOMPARE(lineEdit->text(), QStringLiteral("myBlob"));

    // Unchanged text: editingFinished fires on plain focus-out too, must stay a no-op.
    lineEdit->setText("myBlob");
    editor.blobNameEditingFinished();
    QCOMPARE(ic->blobName(), QStringLiteral("myBlob"));

    // Empty text: also a no-op, must not clear the blob name.
    lineEdit->clear();
    editor.blobNameEditingFinished();
    QCOMPARE(ic->blobName(), QStringLiteral("myBlob"));
}

void TestElementEditor::testBlobNameEditingFinishedRejectsCollision()
{
    WorkSpace workspace;
    auto *ic = new IC();
    workspace.scene()->addItem(ic);
    ICTestHelpers::embedIC(ic, minimalPandaBytes(), QStringLiteral("blobA"),
                            workspace.scene()->contextDir(), workspace.scene()->icRegistry());
    // A second, distinct blob already registered under a different name.
    workspace.scene()->icRegistry()->setBlob(QStringLiteral("blobB"), minimalPandaBytes());

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    ic->setSelected(true);

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditBlobName");
    QVERIFY(lineEdit);
    lineEdit->setText("blobB");

    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    editor.blobNameEditingFinished();

    QVERIFY2(dismisser.dismissCount() >= 1, "the duplicate-name warning dialog must have appeared");
    QCOMPARE(ic->blobName(), QStringLiteral("blobA"));
    QVERIFY(workspace.scene()->icRegistry()->hasBlob(QStringLiteral("blobB")));
}

void TestElementEditor::testBlobNameEditingFinishedRenamesSuccessfully()
{
    WorkSpace workspace;
    auto *ic = new IC();
    workspace.scene()->addItem(ic);
    ICTestHelpers::embedIC(ic, minimalPandaBytes(), QStringLiteral("oldName"),
                            workspace.scene()->contextDir(), workspace.scene()->icRegistry());

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    ic->setSelected(true);

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditBlobName");
    QVERIFY(lineEdit);
    lineEdit->setText("newName");

    editor.blobNameEditingFinished();

    QCOMPARE(ic->blobName(), QStringLiteral("newName"));
    QVERIFY(workspace.scene()->icRegistry()->hasBlob(QStringLiteral("newName")));
    QVERIFY(!workspace.scene()->icRegistry()->hasBlob(QStringLiteral("oldName")));
}

void TestElementEditor::testInputIndexChangedGuardsEmptyOrDisabled()
{
    WorkSpace workspace;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    workspace.scene()->addItem(andGate);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());

    QSignalSpy spy(&editor, &ElementEditor::sendCommand);

    // Empty selection.
    editor.inputIndexChanged(0);
    QCOMPARE(spy.count(), 0);

    // Non-empty selection but explicitly disabled.
    workspace.scene()->clearSelection();
    andGate->setSelected(true);
    editor.setEnabled(false);
    editor.inputIndexChanged(0);
    QCOMPARE(spy.count(), 0);
}

void TestElementEditor::testInputIndexChangedSendsChangePortSizeCommand()
{
    WorkSpace workspace;
    auto *andGate = ElementFactory::buildElement(ElementType::And); // 2..8 inputs, default 2.
    workspace.scene()->addItem(andGate);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    andGate->setSelected(true);

    auto *combo = editor.findChild<QComboBox *>("comboBoxInputSize");
    QVERIFY(combo);
    const int newIdx = combo->findData(4);
    QVERIFY(newIdx >= 0);

    auto *undoStack = workspace.scene()->undoStack();
    const int countBefore = undoStack->count();

    combo->setCurrentIndex(newIdx);

    QCOMPARE(undoStack->count(), countBefore + 1);
    QCOMPARE(andGate->inputSize(), 4);
}

void TestElementEditor::testOutputIndexChangedGuardsEmptyOrDisabled()
{
    WorkSpace workspace;
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary);
    workspace.scene()->addItem(rotary);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());

    QSignalSpy spy(&editor, &ElementEditor::sendCommand);

    // Empty selection.
    editor.outputIndexChanged(0);
    QCOMPARE(spy.count(), 0);

    // Non-empty selection but explicitly disabled.
    workspace.scene()->clearSelection();
    rotary->setSelected(true);
    editor.setEnabled(false);
    editor.outputIndexChanged(0);
    QCOMPARE(spy.count(), 0);
}

void TestElementEditor::testOutputIndexChangedSendsChangePortSizeCommand()
{
    WorkSpace workspace;
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary); // 2..16 outputs, default 2.
    workspace.scene()->addItem(rotary);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    rotary->setSelected(true);

    auto *combo = editor.findChild<QComboBox *>("comboBoxOutputSize");
    QVERIFY(combo);
    const int newIdx = combo->findData(4);
    QVERIFY(newIdx >= 0);

    auto *undoStack = workspace.scene()->undoStack();
    const int countBefore = undoStack->count();

    combo->setCurrentIndex(newIdx);

    QCOMPARE(undoStack->count(), countBefore + 1);
    QCOMPARE(rotary->outputSize(), 4);
}

void TestElementEditor::testOutputValueChangedForInputRotary()
{
    WorkSpace workspace;
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary);
    workspace.scene()->addItem(rotary);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    rotary->setSelected(true);

    auto *combo = editor.findChild<QComboBox *>("comboBoxValue");
    QVERIFY(combo);
    const int idx = combo->findData(1);
    QVERIFY(idx >= 0);

    combo->setCurrentIndex(idx);

    QCOMPARE(rotary->param<int>(ParamId::Position), 1);
}

void TestElementEditor::testOutputValueChangedForRegularInput()
{
    WorkSpace workspace;
    auto *switchElm = ElementFactory::buildElement(ElementType::InputSwitch);
    workspace.scene()->addItem(switchElm);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    switchElm->setSelected(true);
    QVERIFY(!switchElm->isOn());

    auto *combo = editor.findChild<QComboBox *>("comboBoxValue");
    QVERIFY(combo);
    const int idx = combo->findData(1);
    QVERIFY(idx >= 0);

    combo->setCurrentIndex(idx);

    QVERIFY(switchElm->isOn());
}

void TestElementEditor::testInputLockedGuardsEmptyOrDisabled()
{
    WorkSpace workspace;
    auto *switchElm = ElementFactory::buildElement(ElementType::InputSwitch);
    workspace.scene()->addItem(switchElm);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());

    // Empty selection.
    editor.inputLocked(true);
    QVERIFY(!switchElm->isLocked());

    // Non-empty selection but explicitly disabled.
    workspace.scene()->clearSelection();
    switchElm->setSelected(true);
    editor.setEnabled(false);
    editor.inputLocked(true);
    QVERIFY(!switchElm->isLocked());
}

void TestElementEditor::testInputLockedSetsLockState()
{
    WorkSpace workspace;
    auto *switchElm = ElementFactory::buildElement(ElementType::InputSwitch);
    workspace.scene()->addItem(switchElm);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    switchElm->setSelected(true);

    auto *checkbox = editor.findChild<QCheckBox *>("checkBoxLocked");
    QVERIFY(checkbox);
    checkbox->click(); // real UI path: QCheckBox::clicked -> inputLocked(bool)

    QVERIFY(switchElm->isLocked());
}

void TestElementEditor::testTruthTablePopulatesTableAndShows()
{
    WorkSpace workspace;
    auto *tt = ElementFactory::buildElement(ElementType::TruthTable);
    workspace.scene()->addItem(tt);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    tt->setSelected(true);

    QVERIFY(!editor.m_tableBox->isVisible());

    editor.truthTable();

    QVERIFY(editor.m_tableBox->isVisible());
    QCOMPARE(editor.m_table->rowCount(), 1 << tt->inputSize());
    QCOMPARE(editor.m_table->columnCount(), tt->inputSize() + tt->outputSize());
    QCOMPARE(editor.m_table->horizontalHeaderItem(0)->text(), QStringLiteral("A"));
    QCOMPARE(editor.m_table->horizontalHeaderItem(tt->inputSize())->text(), QStringLiteral("S0"));
}

void TestElementEditor::testASceneTheEditorLeftNoLongerReachesIt()
{
    // The editor moves to another tab's scene, and then to none: a truth table changed in the first scene must not open
    // the table of the one selected in the second, nor an undo in the first refill the fields
    WorkSpace left;
    auto *leftTable = ElementFactory::buildElement(ElementType::TruthTable);
    left.scene()->receiveCommand(new AddItemsCommand(QList<QGraphicsItem *>{leftTable}, left.scene()));
    WorkSpace shown;
    auto *shownTable = ElementFactory::buildElement(ElementType::TruthTable);
    shown.scene()->addItem(shownTable);

    ElementEditor editor;
    editor.setScene(left.scene());
    editor.setScene(shown.scene());
    shown.scene()->clearSelection();
    shownTable->setSelected(true);
    QVERIFY(!editor.m_tableBox->isVisible());

    left.scene()->receiveCommand(new ToggleTruthTableOutputCommand(leftTable, 0, left.scene()));
    QVERIFY(!editor.m_tableBox->isVisible());

    // The scene shown does reach it
    shown.scene()->receiveCommand(new ToggleTruthTableOutputCommand(shownTable, 0, shown.scene()));
    QVERIFY(editor.m_tableBox->isVisible());

    editor.setScene(nullptr);
    shown.scene()->undoAction()->trigger();
    QCOMPARE(shown.scene()->undoStack()->index(), 0);
}

void TestElementEditor::testSetTruthTablePropositionTogglesOutputBit()
{
    WorkSpace workspace;
    auto *tt = ElementFactory::buildElement(ElementType::TruthTable);
    workspace.scene()->addItem(tt);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    tt->setSelected(true);

    editor.truthTable();

    const int row = 0;
    const int outputColumn = tt->inputSize();
    const bool bitBefore = tt->param<QBitArray>(ParamId::Table).at(row);
    QCOMPARE(editor.m_table->item(row, outputColumn)->text(), bitBefore ? QStringLiteral("1") : QStringLiteral("0"));

    editor.setTruthTableProposition(row, outputColumn);

    QCOMPARE(tt->param<QBitArray>(ParamId::Table).at(row), !bitBefore);
    QCOMPARE(editor.m_table->item(row, outputColumn)->text(), (!bitBefore) ? QStringLiteral("1") : QStringLiteral("0"));
}

void TestElementEditor::testAudioBoxGuardsNonAudioBoxSelection()
{
    WorkSpace workspace;
    auto *andGate = ElementFactory::buildElement(ElementType::And);
    workspace.scene()->addItem(andGate);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());

    ScopedFileDialogStub dialogStub;

    // Empty selection: m_elements.isEmpty() guard returns before the type check.
    editor.audioBox();
    QCOMPARE(dialogStub.stub.openCallCount, 0);

    // Non-AudioBox selection: no selected element is one.
    workspace.scene()->clearSelection();
    andGate->setSelected(true);
    editor.audioBox();
    QCOMPARE(dialogStub.stub.openCallCount, 0);
}

void TestElementEditor::testAudioBoxCancelledDialogIsNoOp()
{
    WorkSpace workspace;
    auto *audiobox = ElementFactory::buildElement(ElementType::AudioBox);
    workspace.scene()->addItem(audiobox);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    audiobox->setSelected(true);

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.openResult = QString();

    const QString audioBefore = audiobox->param<QString>(ParamId::AudioFile);
    editor.audioBox();

    QCOMPARE(dialogStub.stub.openCallCount, 1);
    QCOMPARE(audiobox->param<QString>(ParamId::AudioFile), audioBefore);
}

void TestElementEditor::testPickingASoundThatCannotBeReadChangesNothing()
{
    // A picked file that cannot be read is reported, and neither the box nor the undo stack changes
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    WorkSpace workspace;
    auto *audiobox = ElementFactory::buildElement(ElementType::AudioBox);
    workspace.scene()->addItem(audiobox);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    audiobox->setSelected(true);

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.openResult = dir.filePath("gone.wav");
    const auto *undoStack = workspace.scene()->undoStack();
    const int countBefore = undoStack->count();
    const QString audioBefore = audiobox->param<QString>(ParamId::AudioFile);

    auto dismisser = TestUtils::AutoDismisser::acceptMessageBox();
    editor.audioBox();

    QCOMPARE(dismisser.dismissCount(), 1);
    QCOMPARE(audiobox->param<QString>(ParamId::AudioFile), audioBefore);
    QCOMPARE(undoStack->count(), countBefore);
}

void TestElementEditor::testAudioBoxSetsAudioAndUpdatesLabel()
{
    WorkSpace workspace;
    auto *audiobox = ElementFactory::buildElement(ElementType::AudioBox);
    workspace.scene()->addItem(audiobox);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    audiobox->setSelected(true);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString audioPath = dir.filePath("tone.wav");
    QFile audioFile(audioPath);
    QVERIFY(audioFile.open(QIODevice::WriteOnly));
    audioFile.close();

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.openResult = audioPath;

    editor.audioBox();

    QCOMPARE(audiobox->param<QString>(ParamId::AudioFile), audioPath);
    auto *lineEdit = editor.findChild<QLineEdit *>("lineCurrentAudioBox");
    QVERIFY(lineEdit);
    QCOMPARE(lineEdit->text(), QFileInfo(audioPath).fileName());
}

void TestElementEditor::testAudioBoxChangeIsUndoable()
{
    // The audio file chosen in the editor is one undo step, which marks the document modified and which undo and redo
    // restore
    WorkSpace workspace;
    auto *audiobox = ElementFactory::buildElement(ElementType::AudioBox);
    workspace.scene()->addItem(audiobox);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    audiobox->setSelected(true);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString audioPath = dir.filePath("tone.wav");
    QFile audioFile(audioPath);
    QVERIFY(audioFile.open(QIODevice::WriteOnly));
    audioFile.close();

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.openResult = audioPath;

    QUndoStack *undoStack = workspace.scene()->undoStack();
    undoStack->setClean();
    const int commandsBefore = undoStack->count();
    const QString audioBefore = audiobox->param<QString>(ParamId::AudioFile);
    editor.audioBox();
    QCOMPARE(audiobox->param<QString>(ParamId::AudioFile), audioPath);
    QCOMPARE(undoStack->count(), commandsBefore + 1);
    QVERIFY(!undoStack->isClean());

    undoStack->undo();
    QCOMPARE(audiobox->param<QString>(ParamId::AudioFile), audioBefore);
    undoStack->redo();
    QCOMPARE(audiobox->param<QString>(ParamId::AudioFile), audioPath);
}

void TestElementEditor::testAudioBoxChangeAppliesToEverySelectedBox()
{
    // With two boxes selected, the chosen file goes to both, and one undo step restores each box's own file
    WorkSpace workspace;
    auto *first = ElementFactory::buildElement(ElementType::AudioBox);
    auto *second = ElementFactory::buildElement(ElementType::AudioBox);
    workspace.scene()->addItem(first);
    workspace.scene()->addItem(second);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString otherPath = dir.filePath("other.wav");
    QFile otherFile(otherPath);
    QVERIFY(otherFile.open(QIODevice::WriteOnly));
    otherFile.close();
    const QString audioPath = dir.filePath("tone.wav");
    QFile audioFile(audioPath);
    QVERIFY(audioFile.open(QIODevice::WriteOnly));
    audioFile.close();
    second->setParam(ParamId::AudioFile, otherPath);
    const QString firstBefore = first->param<QString>(ParamId::AudioFile);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    first->setSelected(true);
    second->setSelected(true);

    ScopedFileDialogStub dialogStub;
    dialogStub.stub.openResult = audioPath;

    QUndoStack *undoStack = workspace.scene()->undoStack();
    const int commandsBefore = undoStack->count();
    editor.audioBox();
    QCOMPARE(first->param<QString>(ParamId::AudioFile), audioPath);
    QCOMPARE(second->param<QString>(ParamId::AudioFile), audioPath);
    QCOMPARE(undoStack->count(), commandsBefore + 1);

    undoStack->undo();
    QCOMPARE(first->param<QString>(ParamId::AudioFile), firstBefore);
    QCOMPARE(second->param<QString>(ParamId::AudioFile), otherPath);
    undoStack->redo();
    QCOMPARE(first->param<QString>(ParamId::AudioFile), audioPath);
    QCOMPARE(second->param<QString>(ParamId::AudioFile), audioPath);
}

void TestElementEditor::testLowercaseTriggerPushesOneCommand()
{
    // The field uppercases a typed letter, which changes its text again: the edit is still one undo step
    WorkSpace workspace;
    auto *inputSwitch = ElementFactory::buildElement(ElementType::InputSwitch);
    workspace.scene()->addItem(inputSwitch);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    inputSwitch->setSelected(true);

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditTrigger");
    QVERIFY(lineEdit);
    QUndoStack *undoStack = workspace.scene()->undoStack();
    const int commandsBefore = undoStack->count();
    QTest::keyClicks(lineEdit, "q");

    QCOMPARE(lineEdit->text(), QString("Q"));
    QCOMPARE(inputSwitch->trigger(), QKeySequence("Q"));
    QCOMPARE(undoStack->count(), commandsBefore + 1);

    undoStack->undo();
    QCOMPARE(inputSwitch->trigger(), QKeySequence());
}

void TestElementEditor::testManyTriggersPlaceholderKeepsItsCase()
{
    // The field uppercases a typed key; the placeholder it shows for a selection of different triggers is not one
    WorkSpace workspace;
    auto *switchA = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *switchB = ElementFactory::buildElement(ElementType::InputSwitch);
    switchA->setTrigger(QKeySequence("A"));
    switchB->setTrigger(QKeySequence("B"));
    workspace.scene()->addItem(switchA);
    workspace.scene()->addItem(switchB);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    QUndoStack *undoStack = workspace.scene()->undoStack();
    const int commandsBefore = undoStack->count();
    switchA->setSelected(true);
    switchB->setSelected(true);

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditTrigger");
    QVERIFY(lineEdit);
    QCOMPARE(lineEdit->text(), editor.m_manyTriggers);
    QCOMPARE(undoStack->count(), commandsBefore);
    QCOMPARE(switchA->trigger(), QKeySequence("A"));
    QCOMPARE(switchB->trigger(), QKeySequence("B"));
}

void TestElementEditor::testSelectingAMultiCharacterTriggerShowsItsName()
{
    // The field shows an element's own trigger name as it is, a Space trigger reading "Space" and not "SPACE", and
    // filling it pushes no command
    WorkSpace workspace;
    auto *inputSwitch = ElementFactory::buildElement(ElementType::InputSwitch);
    inputSwitch->setTrigger(QKeySequence(Qt::Key_Space));
    workspace.scene()->addItem(inputSwitch);

    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    QUndoStack *undoStack = workspace.scene()->undoStack();
    const int commandsBefore = undoStack->count();
    inputSwitch->setSelected(true);

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditTrigger");
    QVERIFY(lineEdit);
    QCOMPARE(lineEdit->text(), QString("Space"));
    QCOMPARE(inputSwitch->trigger(), QKeySequence(Qt::Key_Space));
    QCOMPARE(undoStack->count(), commandsBefore);
}

void TestElementEditor::testTypingALabelIsOneUndoStep()
{
    WorkSpace workspace;
    auto *input = ElementFactory::buildElement(ElementType::InputSwitch);
    workspace.scene()->addItem(input);
    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    input->setSelected(true);
    auto *undoStack = workspace.scene()->undoStack();
    const int commands = undoStack->count();

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditElementLabel");
    QVERIFY(lineEdit);
    lineEdit->setText("a");
    lineEdit->setText("ab");
    lineEdit->setText("abc");
    QCOMPARE(input->label(), QString("abc"));
    QCOMPARE(undoStack->count(), commands + 1);

    // Leaving the field ends the edit: what is typed next is a step of its own
    emit lineEdit->editingFinished();
    lineEdit->setText("abcd");
    QCOMPARE(undoStack->count(), commands + 2);

    undoStack->undo();
    QCOMPARE(input->label(), QString("abc"));
    undoStack->undo();
    QCOMPARE(input->label(), QString());
}

void TestElementEditor::testTypingAFrequencyIsOneUndoStep()
{
    WorkSpace workspace;
    auto *clock = ElementFactory::buildElement(ElementType::Clock);
    workspace.scene()->addItem(clock);
    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    clock->setSelected(true);
    const double frequency = clock->param<double>(ParamId::Frequency);
    auto *undoStack = workspace.scene()->undoStack();
    const int commands = undoStack->count();

    auto *spinBox = editor.findChild<QDoubleSpinBox *>("doubleSpinBoxFrequency");
    QVERIFY(spinBox);
    spinBox->setValue(2.0);
    spinBox->setValue(25.0);
    QCOMPARE(undoStack->count(), commands + 1);
    emit spinBox->editingFinished();
    spinBox->setValue(3.0);
    QCOMPARE(undoStack->count(), commands + 2);

    undoStack->undo();
    QCOMPARE(clock->param<double>(ParamId::Frequency), 25.0);
    undoStack->undo();
    QCOMPARE(clock->param<double>(ParamId::Frequency), frequency);
}

void TestElementEditor::testDraggingASliderIsOneUndoStep()
{
    WorkSpace workspace;
    auto *clock = ElementFactory::buildElement(ElementType::Clock);
    workspace.scene()->addItem(clock);
    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    clock->setSelected(true);
    auto *undoStack = workspace.scene()->undoStack();
    const int commands = undoStack->count();

    // A drag holds the handle down
    auto *slider = editor.findChild<QSlider *>("sliderDelay");
    QVERIFY(slider);
    slider->setSliderDown(true);
    slider->setValue(1);
    slider->setValue(2);
    slider->setValue(3);
    QCOMPARE(clock->param<double>(ParamId::Delay), 3 / 8.0);
    QCOMPARE(undoStack->count(), commands + 1);

    // Releasing the slider ends the drag
    slider->setSliderDown(false);
    slider->setSliderDown(true);
    slider->setValue(4);
    slider->setSliderDown(false);
    QCOMPARE(undoStack->count(), commands + 2);

    undoStack->undo();
    QCOMPARE(clock->param<double>(ParamId::Delay), 3 / 8.0);
    undoStack->undo();
    QCOMPARE(clock->param<double>(ParamId::Delay), 0.0);
}

void TestElementEditor::testSliderKeyStepsAreStepsOfTheirOwn()
{
    // A slider moved with the handle not held (a key, the wheel, a click on the groove) takes an undo step per move,
    // and a later drag merges with none of them
    WorkSpace workspace;
    auto *buzzer = ElementFactory::buildElement(ElementType::Buzzer);
    workspace.scene()->addItem(buzzer);
    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    buzzer->setSelected(true);
    auto *undoStack = workspace.scene()->undoStack();
    auto *slider = editor.findChild<QSlider *>("sliderVolume");
    QVERIFY(slider);
    const int start = slider->value();
    const int step = slider->singleStep();
    const int commands = undoStack->count();

    QTest::keyClick(slider, Qt::Key_Left);
    QTest::keyClick(slider, Qt::Key_Left);
    QCOMPARE(slider->value(), start - 2 * step);
    QCOMPARE(undoStack->count(), commands + 2);

    slider->setSliderDown(true);
    slider->setValue(start - 3 * step);
    slider->setValue(start - 4 * step);
    slider->setSliderDown(false);
    QCOMPARE(undoStack->count(), commands + 3);

    undoStack->undo();
    QCOMPARE(buzzer->param<double>(ParamId::Volume), (start - 2 * step) / 100.0);
    undoStack->undo();
    QCOMPARE(buzzer->param<double>(ParamId::Volume), (start - step) / 100.0);
}

void TestElementEditor::testEachComboPickIsAnUndoStep()
{
    WorkSpace workspace;
    auto *led = ElementFactory::buildElement(ElementType::Led);
    workspace.scene()->addItem(led);
    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    led->setSelected(true);
    const QString color = led->param<QString>(ParamId::Colour);
    auto *undoStack = workspace.scene()->undoStack();
    const int commands = undoStack->count();

    auto *combo = editor.findChild<QComboBox *>("comboBoxColor");
    QVERIFY(combo);
    combo->setCurrentIndex(combo->findData("Blue"));
    combo->setCurrentIndex(combo->findData("Green"));
    QCOMPARE(led->param<QString>(ParamId::Colour), QString("Green"));
    QCOMPARE(undoStack->count(), commands + 2);

    undoStack->undo();
    QCOMPARE(led->param<QString>(ParamId::Colour), QString("Blue"));
    undoStack->undo();
    QCOMPARE(led->param<QString>(ParamId::Colour), color);
}

void TestElementEditor::testANewSelectionStartsAnUndoStep()
{
    WorkSpace workspace;
    auto *first = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *second = ElementFactory::buildElement(ElementType::InputSwitch);
    workspace.scene()->addItem(first);
    workspace.scene()->addItem(second);
    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    first->setSelected(true);
    auto *undoStack = workspace.scene()->undoStack();
    const int commands = undoStack->count();

    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditElementLabel");
    QVERIFY(lineEdit);
    lineEdit->setText("a");
    first->setSelected(false);
    second->setSelected(true);
    second->setSelected(false);
    first->setSelected(true);
    lineEdit->setText("ab");
    QCOMPARE(undoStack->count(), commands + 2);
}

void TestElementEditor::testUndoAndRedoRefillTheFields()
{
    // Undo and redo change the colour without a new selection, and the combo must show the colour the element now has
    WorkSpace workspace;
    auto *led = ElementFactory::buildElement(ElementType::Led);
    workspace.scene()->addItem(led);
    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    led->setSelected(true);
    const QString color = led->param<QString>(ParamId::Colour);

    auto *combo = editor.findChild<QComboBox *>("comboBoxColor");
    QVERIFY(combo);
    combo->setCurrentIndex(combo->findData("Blue"));
    QCOMPARE(led->param<QString>(ParamId::Colour), QString("Blue"));

    workspace.scene()->undoAction()->trigger();
    QCOMPARE(led->param<QString>(ParamId::Colour), color);
    QCOMPARE(combo->currentData().toString(), color);

    // The shown colour is the element's, so picking the other colour applies it again
    combo->setCurrentIndex(combo->findData("Blue"));
    QCOMPARE(led->param<QString>(ParamId::Colour), QString("Blue"));

    workspace.scene()->undoAction()->trigger();
    workspace.scene()->redoAction()->trigger();
    QCOMPARE(led->param<QString>(ParamId::Colour), QString("Blue"));
    QCOMPARE(combo->currentData().toString(), QString("Blue"));
}

void TestElementEditor::testUndoRestoresTheLock()
{
    WorkSpace workspace;
    auto *input = ElementFactory::buildElement(ElementType::InputSwitch);
    workspace.scene()->addItem(input);
    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    input->setSelected(true);

    auto *checkBox = editor.findChild<QCheckBox *>("checkBoxLocked");
    QVERIFY(checkBox);
    checkBox->click();
    QVERIFY(input->isLocked());
    workspace.scene()->undoStack()->undo();
    QVERIFY(!input->isLocked());
    workspace.scene()->undoStack()->redo();
    QVERIFY(input->isLocked());
}

void TestElementEditor::testUndoRestoresTheValueOfAnInput()
{
    WorkSpace workspace;
    auto *input = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *rotary = ElementFactory::buildElement(ElementType::InputRotary);
    workspace.scene()->addItem(input);
    workspace.scene()->addItem(rotary);
    rotary->setOutputSize(4);
    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    input->setSelected(true);
    rotary->setSelected(true);

    auto *combo = editor.findChild<QComboBox *>("comboBoxValue");
    QVERIFY(combo);
    combo->setCurrentText("1");
    QVERIFY(input->isOn());
    QCOMPARE(rotary->param<int>(ParamId::Position), 1);

    workspace.scene()->undoStack()->undo();
    QVERIFY(!input->isOn());
    QCOMPARE(rotary->param<int>(ParamId::Position), 0);
    workspace.scene()->undoStack()->redo();
    QVERIFY(input->isOn());
    QCOMPARE(rotary->param<int>(ParamId::Position), 1);
}

void TestElementEditor::testEditingAFieldLeavesTheOthers()
{
    // The selection's delays and volumes differ, so their fields show no value; a label typed in leaves them
    WorkSpace workspace;
    auto *early = ElementFactory::buildElement(ElementType::Clock);
    auto *late = ElementFactory::buildElement(ElementType::Clock);
    early->setParam(ParamId::Delay, -0.25);
    late->setParam(ParamId::Delay, 0.25);
    auto *quiet = ElementFactory::buildElement(ElementType::Buzzer);
    auto *loud = ElementFactory::buildElement(ElementType::Buzzer);
    quiet->setParam(ParamId::Volume, 0.2);
    loud->setParam(ParamId::Volume, 0.8);
    for (auto *element : QList<Element *>{early, late, quiet, loud}) {
        workspace.scene()->addItem(element);
    }
    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditElementLabel");
    QVERIFY(lineEdit);

    workspace.scene()->clearSelection();
    early->setSelected(true);
    late->setSelected(true);
    lineEdit->setText("clocks");
    QCOMPARE(early->label(), QString("clocks"));
    QCOMPARE(early->param<double>(ParamId::Delay), -0.25);
    QCOMPARE(late->param<double>(ParamId::Delay), 0.25);

    workspace.scene()->clearSelection();
    quiet->setSelected(true);
    loud->setSelected(true);
    lineEdit->setText("buzzers");
    QCOMPARE(quiet->label(), QString("buzzers"));
    QCOMPARE(quiet->param<double>(ParamId::Volume), 0.2);
    QCOMPARE(loud->param<double>(ParamId::Volume), 0.8);
}

void TestElementEditor::testMixedDelaysDragIsOneStep()
{
    // A drag over two clocks with different delays is one undo step: every step of it names both clocks
    WorkSpace workspace;
    auto *early = ElementFactory::buildElement(ElementType::Clock);
    auto *late = ElementFactory::buildElement(ElementType::Clock);
    late->setParam(ParamId::Delay, 0.125);
    workspace.scene()->addItem(early);
    workspace.scene()->addItem(late);
    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    early->setSelected(true);
    late->setSelected(true);
    auto *undoStack = workspace.scene()->undoStack();
    auto *slider = editor.findChild<QSlider *>("sliderDelay");
    QVERIFY(slider);
    QCOMPARE(slider->value(), 0);
    const int commands = undoStack->count();

    // The first move gives the late clock the delay it has
    slider->setSliderDown(true);
    slider->setValue(1);
    slider->setValue(2);
    slider->setSliderDown(false);
    QCOMPARE(early->param<double>(ParamId::Delay), 0.25);
    QCOMPARE(late->param<double>(ParamId::Delay), 0.25);
    QCOMPARE(undoStack->count(), commands + 1);

    undoStack->undo();
    QCOMPARE(early->param<double>(ParamId::Delay), 0.0);
    QCOMPARE(late->param<double>(ParamId::Delay), 0.125);
}

void TestElementEditor::testMixedLabelsTypingIsOneStep()
{
    // Typing into the label field of two switches whose labels differ is one undo step
    WorkSpace workspace;
    auto *first = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *second = ElementFactory::buildElement(ElementType::InputSwitch);
    first->setLabel("a");
    second->setLabel("b");
    workspace.scene()->addItem(first);
    workspace.scene()->addItem(second);
    ElementEditor editor(&workspace);
    editor.setScene(workspace.scene());
    workspace.scene()->clearSelection();
    first->setSelected(true);
    second->setSelected(true);
    auto *undoStack = workspace.scene()->undoStack();
    auto *lineEdit = editor.findChild<QLineEdit *>("lineEditElementLabel");
    QVERIFY(lineEdit);
    const int commands = undoStack->count();

    lineEdit->setText("a");
    lineEdit->setText("ab");
    QCOMPARE(first->label(), QString("ab"));
    QCOMPARE(second->label(), QString("ab"));
    QCOMPARE(undoStack->count(), commands + 1);

    undoStack->undo();
    QCOMPARE(first->label(), QString("a"));
    QCOMPARE(second->label(), QString("b"));
}

void TestElementEditor::testDestroyingTheEditorWithAFocusedField()
{
    // A visible editor window closes as it is destroyed, after its own part is gone, and its focused field reports
    // that it was left: a slot of the editor called then asserts in a debug build (Qt's check that the receiver is
    // still of its type)
    WorkSpace workspace;
    auto *input = ElementFactory::buildElement(ElementType::InputSwitch);
    workspace.scene()->addItem(input);
    auto *editor = new ElementEditor();
    editor->setScene(workspace.scene());
    workspace.scene()->clearSelection();
    input->setSelected(true);
    QVERIFY(editor->isWindow());
    showAndActivate(editor);
    QCOMPARE(QApplication::activeWindow(), editor);

    auto *lineEdit = editor->findChild<QLineEdit *>("lineEditElementLabel");
    QVERIFY(lineEdit);
    lineEdit->setFocus();
    QVERIFY(lineEdit->hasFocus());
    QTest::keyClicks(lineEdit, "x");
    QSignalSpy finished(lineEdit, &QLineEdit::editingFinished);

    delete editor;
    QCOMPARE(finished.count(), 1);
    QCOMPARE(input->label(), QString("x"));
}

void TestElementEditor::testWritesMatchGolden()
{
    // Each property kind every creatable type offers, written once through the editor's own widget or dialog: the
    // value written, what the element held before and after, and the commands the write pushed. A truth table is
    // edited in a dialog of its own, which is not driven here.
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString imagePath = dir.filePath("custom.png");
    QPixmap image(4, 4);
    image.fill(Qt::red);
    QVERIFY(image.save(imagePath, "PNG"));
    const QString audioPath = dir.filePath("tone.wav");
    QFile audioFile(audioPath);
    QVERIFY(audioFile.open(QIODevice::WriteOnly));
    audioFile.close();

    QStringList lines;
    for (const ElementType type : TestUtils::dumpedTypes()) {
        if (!ElementFactory::hasCreator(type)) {
            lines << QString("%1 %2").arg(QLatin1String(TestUtils::kNoCreator), TestUtils::snapshotType(type));
            continue;
        }
        const std::unique_ptr<Element> fresh(ElementFactory::buildElement(type));
        for (const TestUtils::PropertyKind kind : TestUtils::propertyKinds(computeCapabilities({fresh.get()}))) {
            WorkSpace workspace;
            auto *element = ElementFactory::buildElement(type);
            workspace.scene()->addItem(element);
            ElementEditor editor(&workspace);
            editor.setScene(workspace.scene());
            workspace.scene()->clearSelection();
            element->setSelected(true);

            const QString before = editedValue(element, kind);
            auto *undoStack = workspace.scene()->undoStack();
            const int commandsBefore = undoStack->count();
            QString written;
            switch (kind) {
            case TestUtils::PropertyKind::Label:
                written = "Edited";
                editor.findChild<QLineEdit *>("lineEditElementLabel")->setText(written);
                break;
            case TestUtils::PropertyKind::Color: {
                auto *combo = editor.findChild<QComboBox *>("comboBoxColor");
                const int index = (combo->currentIndex() + 1) % combo->count();
                written = combo->itemText(index);
                combo->setCurrentIndex(index);
                break;
            }
            case TestUtils::PropertyKind::Frequency: {
                auto *spinBox = editor.findChild<QDoubleSpinBox *>("doubleSpinBoxFrequency");
                const double value = (spinBox->value() < spinBox->maximum()) ? spinBox->value() + spinBox->singleStep()
                                                                             : spinBox->value() - spinBox->singleStep();
                written = TestUtils::snapshotNumber(value);
                spinBox->setValue(value);
                break;
            }
            case TestUtils::PropertyKind::Delay:
            case TestUtils::PropertyKind::Volume: {
                const bool delay = (kind == TestUtils::PropertyKind::Delay);
                auto *slider = editor.findChild<QSlider *>(delay ? "sliderDelay" : "sliderVolume");
                const int value = (slider->value() < slider->maximum()) ? slider->value() + 1 : slider->value() - 1;
                written = QString::number(value);
                slider->setValue(value);
                break;
            }
            case TestUtils::PropertyKind::AudioBox: {
                ScopedFileDialogStub dialogStub;
                dialogStub.stub.openResult = audioPath;
                written = QFileInfo(audioPath).fileName();
                editor.audioBox();
                break;
            }
            case TestUtils::PropertyKind::Trigger:
                written = "q";
                editor.findChild<QLineEdit *>("lineEditTrigger")->setText(written);
                break;
            case TestUtils::PropertyKind::TruthTable:
                written = "-";
                break;
            case TestUtils::PropertyKind::Appearance: {
                // A multi-state element's appearance goes through its state tiles, which only a shown editor offers.
                showAndActivate(&editor);
                ScopedFileDialogStub dialogStub;
                dialogStub.stub.openResult = imagePath;
                written = QFileInfo(imagePath).fileName();
                editor.updateElementAppearance();
                break;
            }
            case TestUtils::PropertyKind::WirelessModeSelector: {
                auto *combo = editor.findChild<QComboBox *>("comboBoxWirelessMode");
                written = combo->itemText(static_cast<int>(WirelessMode::Tx));
                combo->setCurrentIndex(static_cast<int>(WirelessMode::Tx));
                break;
            }
            }

            QStringList pushed;
            for (int command = commandsBefore; command < undoStack->count(); ++command) {
                pushed << TestUtils::snapshotQuoted(undoStack->command(command)->text());
            }
            lines << QString("T %1 %2 wrote=%3 before=%4 after=%5 pushed=[%6]")
                         .arg(TestUtils::snapshotType(type), TestUtils::snapshotPropertyKind(kind),
                              TestUtils::snapshotQuoted(written), before, editedValue(element, kind),
                              pushed.join(','));
        }
    }

    const QString golden = QString(QUOTE(CURRENTDIR)) + "/Integration/Properties/writes.txt";
    const QString mismatch = TestUtils::compareWithGolden(golden, lines.join('\n') + '\n');
    QVERIFY2(mismatch.isEmpty(), qPrintable(mismatch));
}
