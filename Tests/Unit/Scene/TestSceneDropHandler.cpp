// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Scene/TestSceneDropHandler.h"

#include <memory>

#include <QCoreApplication>
#include <QDataStream>
#include <QFile>
#include <QGraphicsPixmapItem>
#include <QGraphicsSceneEvent>
#include <QMimeData>
#include <QPointer>
#include <QScopeGuard>
#include <QScrollBar>
#include <QTemporaryDir>

#include "App/Core/Application.h"
#include "App/Core/DragDropPayload.h"
#include "App/Core/MimeTypes.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/ElementLabel.h"
#include "App/Element/IC.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/Presentation/ElementPictures.h"
#include "App/Scene/ClipboardManager.h"
#include "App/Scene/DragPreview.h"
#include "App/Scene/GraphicsView.h"
#include "App/Scene/Scene.h"
#include "App/Scene/SceneDropHandler.h"
#include "App/Scene/Workspace.h"
#include "App/Wiring/Connection.h"
#include "Tests/Common/TestUtils.h"

namespace TestSceneDropHandlerHelpers {

/// Sends \a mimeData's drag event of \a type to \a scene at \a scenePos.
void sendDragEvent(Scene *scene, const QEvent::Type type, const QMimeData *mimeData, const QPointF scenePos)
{
    QGraphicsSceneDragDropEvent event(type);
    event.setMimeData(mimeData);
    event.setScenePos(scenePos);
    event.setProposedAction(Qt::CopyAction);
    event.setPossibleActions(Qt::CopyAction);
    QCoreApplication::sendEvent(scene, &event);
}

/**
 * \brief Shows \a workspace with a scene rect smaller than its viewport, as a zoom out past the rect leaves it.
 * \details Qt centres such a rect, and the scroll bars, ranged 0 to 0, do not say where the view is. They are kept
 * hidden: one that hides or shows resizes the viewport, and the view grows the rect then.
 */
bool showCentredScene(WorkSpace &workspace)
{
    workspace.view()->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    workspace.view()->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    workspace.resize(800, 600);
    workspace.show();
    if (!QTest::qWaitForWindowExposed(&workspace)) {
        return false;
    }
    workspace.scene()->setSceneRect(0, 0, 400, 300);
    QTest::qWait(0);
    return workspace.view()->horizontalScrollBar()->maximum() == workspace.view()->horizontalScrollBar()->minimum();
}

/// Returns the payload the palette writes for an element of \a type; an embedded IC's names the blob \a blobName.
QByteArray palettePayload(const ElementType type, const QString &icFile = {}, const QString &blobName = {})
{
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    stream << QPoint(0, 0) << type << icFile << !blobName.isEmpty() << blobName;
    return data;
}

/// Returns the drag's picture in \a scene: its one pixmap item with no parent, which no element or wire is.
QGraphicsPixmapItem *dragGhost(const Scene *scene)
{
    const auto items = scene->items();
    for (auto *item : items) {
        if (auto *pixmapItem = qgraphicsitem_cast<QGraphicsPixmapItem *>(item); pixmapItem && !item->parentItem()) {
            return pixmapItem;
        }
    }
    return nullptr;
}

/// Drops an And dragged from the palette on \a scene at \a scenePos.
void dropFromPalette(Scene *scene, const QPointF scenePos)
{
    const ElementLabel label(ElementPictures::typePicture(ElementType::And), ElementType::And, "");
    const std::unique_ptr<QMimeData> mimeData(label.mimeData());
    sendDragEvent(scene, QEvent::GraphicsSceneDragEnter, mimeData.get(), scenePos);
    sendDragEvent(scene, QEvent::GraphicsSceneDrop, mimeData.get(), scenePos);
}

} // namespace TestSceneDropHandlerHelpers

void TestSceneDropHandler::testIsSupportedDropFormatRecognizesAllFourMimeTypes()
{
    const QByteArray payload = TestSceneDropHandlerHelpers::palettePayload(ElementType::And);
    QMimeData dragDrop;
    dragDrop.setData(MimeType::DragDrop, payload);
    QVERIFY(SceneDropHandler::isSupportedDropFormat(&dragDrop));

    QMimeData dragDropLegacy;
    dragDropLegacy.setData(MimeType::DragDropLegacy, payload);
    QVERIFY(SceneDropHandler::isSupportedDropFormat(&dragDropLegacy));

    QMimeData cloneDrag;
    cloneDrag.setData(MimeType::CloneDrag, QByteArray());
    QVERIFY(SceneDropHandler::isSupportedDropFormat(&cloneDrag));

    QMimeData cloneDragLegacy;
    cloneDragLegacy.setData(MimeType::CloneDragLegacy, QByteArray());
    QVERIFY(SceneDropHandler::isSupportedDropFormat(&cloneDragLegacy));
}

void TestSceneDropHandler::testIsSupportedDropFormatRejectsUnrecognizedMimeType()
{
    QMimeData plainText;
    plainText.setData("text/plain", QByteArray("hello"));
    QVERIFY(!SceneDropHandler::isSupportedDropFormat(&plainText));
}

void TestSceneDropHandler::testAPayloadThatDoesNotReadIsRefusedWhileItIsDragged()
{
    // Another program's bytes, a payload cut short, or an element type this build cannot create
    using TestSceneDropHandlerHelpers::palettePayload;
    const QByteArray whole = palettePayload(ElementType::IC, "circuit.panda");
    for (const QByteArray &payload : {QByteArray(), QByteArray("not a payload"), whole.first(whole.size() - 12),
                                      palettePayload(static_cast<ElementType>(9999)), palettePayload(ElementType::Unknown)}) {
        QMimeData mimeData;
        mimeData.setData(MimeType::DragDrop, payload);
        QVERIFY2(!SceneDropHandler::isSupportedDropFormat(&mimeData), payload.toHex().constData());
        QVERIFY(!readDragDropPayload(&mimeData));
    }

    // Cut at each length; only one that ends with the file name, or with the embedded flag, is whole, as older versions
    // wrote them
    const qsizetype blobNameSize = 4;
    for (qsizetype size = 0; size < whole.size(); ++size) {
        QMimeData mimeData;
        mimeData.setData(MimeType::DragDrop, whole.first(size));
        const bool readable = (size == whole.size() - blobNameSize) || (size == whole.size() - blobNameSize - 1);
        QVERIFY2(readDragDropPayload(&mimeData).has_value() == readable, qPrintable(QString::number(size)));
    }
}

void TestSceneDropHandler::testADropThatDoesNotLoadIsReported_data()
{
    using TestSceneDropHandlerHelpers::palettePayload;
    QTest::addColumn<QString>("format");
    QTest::addColumn<QByteArray>("payload");

    QTest::newRow("an IC whose file is gone") << QString(MimeType::DragDrop) << palettePayload(ElementType::IC, "gone.panda");
    QTest::newRow("a sub-circuit the circuit does not hold")
        << QString(MimeType::DragDrop) << palettePayload(ElementType::IC, {}, "not_here");

    Element gate{ElementType::And};
    QByteArray items;
    QDataStream itemStream(&items, QIODevice::WriteOnly);
    Serialization::serialize({&gate}, itemStream, {.purpose = SerializationPurpose::InMemorySnapshot});
    QByteArray clone;
    QDataStream stream(&clone, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    stream << QPointF() << QPointF();
    QTest::newRow("a clone cut short") << QString(MimeType::CloneDrag) << (clone + items.first(items.size() / 2));
}

void TestSceneDropHandler::testADropThatDoesNotLoadIsReported()
{
    QFETCH(QString, format);
    QFETCH(QByteArray, payload);
    TestUtils::ScopedInteractiveReports reporting;
    WorkSpace workspace;
    auto *scene = workspace.scene();
    QTemporaryDir dir;
    scene->setContextDir(dir.path());
    QMimeData mimeData;
    mimeData.setData(format, payload);
    QGraphicsSceneDragDropEvent event(QEvent::GraphicsSceneDrop);
    event.setMimeData(&mimeData);
    event.setProposedAction(Qt::CopyAction);

    // Called as Qt calls it, without the application's last-resort catch, which a throw does not reach on every platform
    try {
        static_cast<QObject *>(scene)->event(&event);
    } catch (const std::exception &e) {
        QFAIL(qPrintable(QStringLiteral("the drop threw: %1").arg(e.what())));
    }
    QCOMPARE(TestUtils::visibleMessageBoxes().size(), 1);
    QCOMPARE(scene->elements().size(), 0);
    QCOMPARE(scene->undoStack()->count(), 0);
}

void TestSceneDropHandler::testHandleCloneDragClonesSelectionAtOffsetPosition()
{
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    SceneDropHandler handler(scene);

    // Positions/offset are multiples of the grid snap unit (Constants::gridSize / 2 == 8) so
    // the drop's grid snap doesn't perturb the expected result below.
    auto *gate = ElementFactory::buildElement(ElementType::And);
    gate->setPos(48, 48);
    scene->addItem(gate);
    gate->setSelected(true);

    const qsizetype countBefore = scene->elements().size();

    // Build a real clone-drag payload matching ClipboardManager::serializeItems()'s wire
    // format: header + drag-start mouse pos + selection centroid + serialized selection.
    QByteArray itemData;
    QDataStream writeStream(&itemData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(writeStream);
    const QPointF dragStartPos = gate->pos();
    writeStream << dragStartPos;
    writeStream << gate->pos(); // centroid of the single selected element (unused by the reader)
    Serialization::serialize({gate}, writeStream, {.purpose = SerializationPurpose::InMemorySnapshot});

    QMimeData mimeData;
    mimeData.setData(MimeType::CloneDrag, itemData);

    QGraphicsSceneDragDropEvent event(QEvent::GraphicsSceneDrop);
    event.setMimeData(&mimeData);
    const QPointF dropOffset(96, 0);
    event.setScenePos(dragStartPos + dropOffset);

    handler.handleCloneDrag(&event);

    QCOMPARE(scene->elements().size(), countBefore + 1);

    Element *clone = nullptr;
    for (auto *elm : scene->elements()) {
        if (elm != gate) {
            clone = elm;
        }
    }
    QVERIFY2(clone, "handleCloneDrag() must add a new cloned element distinct from the original");
    QVERIFY2(clone->isSelected(), "The newly cloned element must end up selected");
    QCOMPARE(clone->pos(), gate->pos() + dropOffset);

    // The original selected element must be untouched by the clone.
    QCOMPARE(gate->pos(), dragStartPos);
}

void TestSceneDropHandler::testHandleCloneDragAcceptsLegacyMimeFormat()
{
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    SceneDropHandler handler(scene);

    auto *gate = ElementFactory::buildElement(ElementType::And);
    gate->setPos(48, 48);
    scene->addItem(gate);
    gate->setSelected(true);

    const qsizetype countBefore = scene->elements().size();

    QByteArray itemData;
    QDataStream writeStream(&itemData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(writeStream);
    const QPointF dragStartPos = gate->pos();
    writeStream << dragStartPos;
    writeStream << gate->pos();
    Serialization::serialize({gate}, writeStream, {.purpose = SerializationPurpose::InMemorySnapshot});

    QMimeData mimeData;
    mimeData.setData(MimeType::CloneDragLegacy, itemData);

    QGraphicsSceneDragDropEvent event(QEvent::GraphicsSceneDrop);
    event.setMimeData(&mimeData);
    event.setScenePos(dragStartPos);

    handler.handleCloneDrag(&event);

    QCOMPARE(scene->elements().size(), countBefore + 1);
}

void TestSceneDropHandler::testHandleNewElementDropAddsElementAtScenePosition()
{
    // Real palette-drag payload via ElementLabel::mimeData() -- the actual production
    // producer of this wire format (offset, elementType, icFileName, isEmbedded, ...).
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    SceneDropHandler handler(scene);

    const qsizetype countBefore = scene->elements().size();

    const QPixmap pixmap = ElementPictures::typePicture(ElementType::And);
    ElementLabel label(pixmap, ElementType::And, "");
    auto mimeData = std::unique_ptr<QMimeData>(label.mimeData());

    // Decode the payload's real offset from the same bytes handleNewElementDrop() will read,
    // rather than recomputing it independently -- ElementLabel stores the pixmap in a QLabel,
    // whose reported rect() isn't guaranteed to exactly match a freshly-fetched pixmap's rect().
    QDataStream offsetStream(mimeData->data(MimeType::DragDrop));
    Serialization::readPandaHeader(offsetStream);
    const DragDropPayload payload = readDragDropPayload(offsetStream);

    QGraphicsSceneDragDropEvent event(QEvent::GraphicsSceneDrop);
    event.setMimeData(mimeData.get());
    const QPointF dropScenePos(200, 200);
    event.setScenePos(dropScenePos);

    handler.handleNewElementDrop(&event);

    QCOMPARE(scene->elements().size(), countBefore + 1);

    Element *added = nullptr;
    for (auto *elm : scene->elements()) {
        if (elm->elementType() == ElementType::And) {
            added = elm;
        }
    }
    QVERIFY2(added, "handleNewElementDrop() must add a new And element from the payload");
    QVERIFY2(added->isSelected(), "The newly dropped element must end up selected");
    // setPos() here runs after the element is already in the scene, so
    // Element::itemChange()'s 8px half-grid snap applies to the raw computed position.
    const QPointF rawPos = dropScenePos - payload.offset;
    const QPointF snappedPos(qRound(rawPos.x() / 8.0) * 8, qRound(rawPos.y() / 8.0) * 8);
    QCOMPARE(added->pos(), snappedPos);
}

void TestSceneDropHandler::testAddFromMimeDataAddsElementAtGivenScenePos()
{
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    SceneDropHandler handler(scene);

    const qsizetype countBefore = scene->elements().size();

    const QPixmap pixmap = ElementPictures::typePicture(ElementType::Or);
    ElementLabel label(pixmap, ElementType::Or, "");
    QMimeData *mimeData = label.mimeData(); // addFromMimeData() takes ownership (deleteLater)

    const QPointF targetPos(96, 96); // grid-aligned, no snap surprise
    handler.addFromMimeData(mimeData, targetPos);

    QCOMPARE(scene->elements().size(), countBefore + 1);

    Element *added = nullptr;
    for (auto *elm : scene->elements()) {
        if (elm->elementType() == ElementType::Or) {
            added = elm;
        }
    }
    QVERIFY2(added, "addFromMimeData() must add a new Or element from the payload");
    QVERIFY2(added->isSelected(), "The newly added element must end up selected");
    QCOMPARE(added->pos(), targetPos);
}

void TestSceneDropHandler::testAddFromMimeDataKeepsDefaultPositionWhenScenePosOmitted()
{
    // With no scenePos argument, the element keeps whatever default position
    // ElementFactory::buildElement() gives it (the scene origin), rather than being moved.
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    SceneDropHandler handler(scene);

    const QPixmap pixmap = ElementPictures::typePicture(ElementType::Not);
    ElementLabel label(pixmap, ElementType::Not, "");
    QMimeData *mimeData = label.mimeData();

    handler.addFromMimeData(mimeData);

    Element *added = nullptr;
    for (auto *elm : scene->elements()) {
        if (elm->elementType() == ElementType::Not) {
            added = elm;
        }
    }
    QVERIFY2(added, "addFromMimeData() must add a new Not element from the payload");
    QCOMPARE(added->pos(), QPointF(0, 0));
}

void TestSceneDropHandler::testAddFromMimeDataThatDoesNotReadReclaimsTheMimeData()
{
    // The handler owns the payload from the start: one whose header does not read is still deleted
    WorkSpace workspace;
    SceneDropHandler handler(workspace.scene());
    auto *mimeData = new QMimeData();
    mimeData->setData(MimeType::DragDrop, QByteArray("not a payload"));
    const QPointer<QMimeData> watcher(mimeData);

    QVERIFY_THROWS_EXCEPTION(std::exception, handler.addFromMimeData(mimeData));
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);

    QVERIFY(watcher.isNull());
    QCOMPARE(workspace.scene()->elements().size(), 0);
}

void TestSceneDropHandler::testPaletteDragGhostIsWhereTheDropPutsTheElement()
{
    using namespace TestSceneDropHandlerHelpers;
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    const ElementLabel label(ElementPictures::typePicture(ElementType::And), ElementType::And, "");
    const std::unique_ptr<QMimeData> mimeData(label.mimeData());
    const DragPreview::Scope preview(label.dragPicture());

    sendDragEvent(scene, QEvent::GraphicsSceneDragEnter, mimeData.get(), QPointF(150, 133));
    // Off the grid, so the ghost and the drop both snap
    const QPointF dropPos(203, 197);
    sendDragEvent(scene, QEvent::GraphicsSceneDragMove, mimeData.get(), dropPos);
    const auto *ghost = dragGhost(scene);
    QVERIFY(ghost);
    const QPointF ghostPos = ghost->pos();
    QCOMPARE(ghost->boundingRect().size(), label.pixmap().deviceIndependentSize());

    sendDragEvent(scene, QEvent::GraphicsSceneDrop, mimeData.get(), dropPos);
    QVERIFY(!dragGhost(scene));
    QCOMPARE(scene->elements().size(), 1);
    QCOMPARE(scene->elements().constFirst()->pos(), ghostPos);
}

void TestSceneDropHandler::testIcDragGhostIsTheIcTheDropPuts()
{
    using namespace TestSceneDropHandlerHelpers;
    // Six inputs make the IC taller than the palette's icon, so a ghost of the icon would have another size and place
    WorkSpace source;
    for (int i = 0; i < 6; ++i) {
        source.scene()->addItem(ElementFactory::buildElement(ElementType::InputSwitch));
    }
    source.scene()->addItem(ElementFactory::buildElement(ElementType::Led));
    QByteArray bytes;
    QDataStream stream(&bytes, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    source.save(stream);

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    scene->icRegistry()->registerBlob("sixinputs", bytes);
    const QPixmap icon(":/Components/Logic/ic-panda-embedded.svg");
    const ElementLabel label(icon, ElementType::IC, "sixinputs", nullptr, true);
    const std::unique_ptr<QMimeData> mimeData(label.mimeData());
    const DragPreview::Scope preview(label.dragPicture());

    sendDragEvent(scene, QEvent::GraphicsSceneDragEnter, mimeData.get(), QPointF(150, 133));
    const QPointF dropPos(203, 197);
    sendDragEvent(scene, QEvent::GraphicsSceneDragMove, mimeData.get(), dropPos);
    const auto *ghost = dragGhost(scene);
    QVERIFY(ghost);
    const QRectF ghostRect = ghost->sceneBoundingRect();
    QVERIFY(ghostRect.height() > icon.height());
    // The IC built for the picture is not in the circuit
    QVERIFY(scene->elements().isEmpty());

    sendDragEvent(scene, QEvent::GraphicsSceneDrop, mimeData.get(), dropPos);
    QVERIFY(!dragGhost(scene));
    QCOMPARE(scene->elements().size(), 1);
    QCOMPARE(scene->elements().constFirst()->sceneBoundingRect(), ghostRect);
}

void TestSceneDropHandler::testIcDragGhostDoesNotMigrateTheFile()
{
    // A drag over the scene may end elsewhere, so it leaves a file of an older format as it is; the drop migrates it
    using namespace TestSceneDropHandlerHelpers;
    const QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("dflipflop.panda");
    QVERIFY(QFile::copy(TestUtils::backwardCompatibilityDir() + "v4.1.9/dflipflop.panda", path));
    QFile::setPermissions(path, QFile::ReadOwner | QFile::WriteOwner);
    const auto fileBytes = [&path] {
        QFile file(path);
        return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
    };
    const QByteArray before = fileBytes();
    QVERIFY(!before.isEmpty());

    WorkSpace workspace;
    Scene *scene = workspace.scene();
    const ElementLabel label(QPixmap(":/Components/Logic/ic-panda.svg"), ElementType::IC, path);
    const std::unique_ptr<QMimeData> mimeData(label.mimeData());
    const DragPreview::Scope preview(label.dragPicture());

    Application::migrationEnabled = true;
    const auto guard = qScopeGuard([] { Application::migrationEnabled = false; });
    sendDragEvent(scene, QEvent::GraphicsSceneDragEnter, mimeData.get(), QPointF(200, 200));
    QVERIFY(dragGhost(scene));
    QCOMPARE(fileBytes(), before);
    QVERIFY(Application::migrationEnabled);

    sendDragEvent(scene, QEvent::GraphicsSceneDrop, mimeData.get(), QPointF(200, 200));
    QCOMPARE(scene->elements().size(), 1);
    QVERIFY(fileBytes() != before);
}

void TestSceneDropHandler::testDragWithNothingToShowHasNoGhost_data()
{
    QTest::addColumn<QString>("format");
    QTest::addColumn<QByteArray>("payload");
    QTest::addColumn<bool>("accepted");

    const auto payloadOf = [](const ElementLabel &label) {
        const std::unique_ptr<QMimeData> mimeData(label.mimeData());
        return mimeData->data(MimeType::DragDrop);
    };
    const QPixmap icon = ElementPictures::typePicture(ElementType::And);
    // Another process's drag sets no picture here
    QTest::newRow("another process's element")
        << MimeType::DragDrop << payloadOf(ElementLabel(icon, ElementType::And, "")) << true;
    QTest::newRow("another process's copy") << MimeType::CloneDrag << QByteArray("a selection") << true;
    QTest::newRow("an IC file that is gone")
        << MimeType::DragDrop << payloadOf(ElementLabel(icon, ElementType::IC, "gone.panda")) << true;
    QTest::newRow("an embedded IC that is gone")
        << MimeType::DragDrop << payloadOf(ElementLabel(icon, ElementType::IC, "gone", nullptr, true)) << true;
    QTest::newRow("a payload that does not read") << MimeType::DragDrop << QByteArray("not a payload") << false;
}

void TestSceneDropHandler::testDragWithNothingToShowHasNoGhost()
{
    // The scene accepts a drag that names an element, and the drop reports what is wrong with it; one that does not read
    // it refuses
    using namespace TestSceneDropHandlerHelpers;
    QFETCH(const QString, format);
    QFETCH(const QByteArray, payload);
    QFETCH(const bool, accepted);
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    QMimeData mimeData;
    mimeData.setData(format, payload);

    // Asked directly too: thrown from an event, an error would reach the user as a dialog at each move, and not the test
    QVERIFY(SceneDropHandler(scene).previewPicture(&mimeData).pixmap.isNull());

    for (const auto type : {QEvent::GraphicsSceneDragEnter, QEvent::GraphicsSceneDragMove}) {
        QGraphicsSceneDragDropEvent event(type);
        event.setMimeData(&mimeData);
        event.setProposedAction(Qt::CopyAction);
        event.setPossibleActions(Qt::CopyAction);
        QCoreApplication::sendEvent(scene, &event);
        QCOMPARE(event.dropAction() == Qt::CopyAction, accepted);
        QVERIFY(!dragGhost(scene));
    }
    QVERIFY(scene->elements().isEmpty());
}

void TestSceneDropHandler::testCloneDragGhostIsWhereTheDropPutsTheCopies()
{
    using namespace TestSceneDropHandlerHelpers;
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    auto *gate = ElementFactory::buildElement(ElementType::And);
    gate->setPos(48, 48);
    scene->addItem(gate);
    gate->setSelected(true);
    // Zoomed in, so the picture holds more pixels than the selection's size in the scene
    workspace.view()->scale(2.0, 2.0);
    // Gives the scene a background brush, which the picture must leave out
    scene->updateTheme();

    const QPointF pressPos = gate->pos() + QPointF(20, 20);
    const DragPreview::Picture picture = scene->clipboardManager()->selectionDragPicture(pressPos);
    QVERIFY(!picture.pixmap.isNull());
    const QSizeF sceneSize = gate->sceneBoundingRect().adjusted(-8, -8, 8, 8).size();
    QVERIFY(picture.pixmap.width() > sceneSize.width());
    QCOMPARE(picture.pixmap.deviceIndependentSize(), sceneSize);
    // Clear in the padding, where no element is, and drawn at the gate's centre
    const QImage image = picture.pixmap.toImage();
    QCOMPARE(image.pixelColor(0, 0).alpha(), 0);
    QVERIFY(image.pixelColor(image.width() / 2, image.height() / 2).alpha() > 0);
    const DragPreview::Scope preview(picture);

    QByteArray itemData;
    QDataStream stream(&itemData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    stream << pressPos << gate->pos();
    Serialization::serialize({gate}, stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    QMimeData mimeData;
    mimeData.setData(MimeType::CloneDrag, itemData);

    // A travel off the grid, so the ghost and the drop both snap
    const QPointF dropPos = pressPos + QPointF(101, 37);
    sendDragEvent(scene, QEvent::GraphicsSceneDragEnter, &mimeData, pressPos);
    sendDragEvent(scene, QEvent::GraphicsSceneDragMove, &mimeData, dropPos);
    const auto *ghost = dragGhost(scene);
    QVERIFY(ghost);
    const QPointF ghostPos = ghost->pos();

    sendDragEvent(scene, QEvent::GraphicsSceneDrop, &mimeData, dropPos);
    QVERIFY(!dragGhost(scene));
    QCOMPARE(scene->elements().size(), 2);
    const auto selected = scene->selectedElements();
    QCOMPARE(selected.size(), 1);
    // The ghost's corner is as far from the copy as the picture's from the original
    QCOMPARE(ghostPos - selected.constFirst()->pos(), picture.topLeft - gate->pos());
}

void TestSceneDropHandler::testSelectionDragPictureKeepsHiddenItemsHidden()
{
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    // An input, since hiding the gates would hide and so deselect one
    auto *selected = ElementFactory::buildElement(ElementType::InputSwitch);
    scene->addItem(selected);
    selected->setSelected(true);
    auto *shown = ElementFactory::buildElement(ElementType::Led);
    shown->setPos(0, 200);
    scene->addItem(shown);
    auto *source = ElementFactory::buildElement(ElementType::And);
    source->setPos(200, 0);
    scene->addItem(source);
    auto *target = ElementFactory::buildElement(ElementType::And);
    target->setPos(400, 0);
    scene->addItem(target);
    auto *wire = new Connection();
    wire->setStartPort(source->outputPort(0));
    wire->setEndPort(target->inputPort(0));
    scene->addItem(wire);

    scene->showWires(false);
    scene->showGates(false);
    QVERIFY(!wire->isVisible());
    QVERIFY(!source->isVisible());

    const DragPreview::Picture picture = scene->clipboardManager()->selectionDragPicture(QPointF(20, 20));

    QVERIFY(!picture.pixmap.isNull());
    QVERIFY(!wire->isVisible());
    QVERIFY(!source->isVisible());
    QVERIFY(shown->isVisible());
}

void TestSceneDropHandler::testDragGhostLeavesWithTheDrag()
{
    using namespace TestSceneDropHandlerHelpers;
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    const ElementLabel label(ElementPictures::typePicture(ElementType::And), ElementType::And, "");
    const std::unique_ptr<QMimeData> mimeData(label.mimeData());
    const DragPreview::Scope preview(label.dragPicture());

    sendDragEvent(scene, QEvent::GraphicsSceneDragEnter, mimeData.get(), QPointF(100, 100));
    QVERIFY(dragGhost(scene));
    sendDragEvent(scene, QEvent::GraphicsSceneDragLeave, mimeData.get(), QPointF(100, 100));
    QVERIFY(!dragGhost(scene));
    // And comes back with it
    sendDragEvent(scene, QEvent::GraphicsSceneDragEnter, mimeData.get(), QPointF(100, 100));
    QVERIFY(dragGhost(scene));
}

void TestSceneDropHandler::testBlankDragPixmapIsOneTransparentPixel()
{
    // Not a null pixmap, for which some platforms draw a marker of their own
    const QPixmap blank = DragPreview::blankQDragPixmap();
    QCOMPARE(blank.size(), QSize(1, 1));
    QCOMPARE(blank.toImage().pixelColor(0, 0).alpha(), 0);
}

void TestSceneDropHandler::testPaletteDropGrowsTheSceneOverTheElement()
{
    using namespace TestSceneDropHandlerHelpers;
    WorkSpace workspace;
    QVERIFY(showCentredScene(workspace));
    Scene *scene = workspace.scene();
    GraphicsView *view = workspace.view();
    const QPointF corner = view->mapToScene(QPoint(0, 0));

    // Near the viewport's far corner, past the scene rect
    const QPointF dropPos = view->mapToScene(QPoint(view->viewport()->width() - 40, view->viewport()->height() - 40));
    dropFromPalette(scene, dropPos);

    QCOMPARE(scene->elements().size(), 1);
    QVERIFY(scene->sceneRect().contains(scene->elements().constFirst()->sceneBoundingRect()));
    // Whatever the drop queued runs before the view is compared
    QTest::qWait(0);
    QCOMPARE(view->mapToScene(QPoint(0, 0)), corner);
}

void TestSceneDropHandler::testAddWithoutADragGrowsTheSceneOverTheElement()
{
    using namespace TestSceneDropHandlerHelpers;
    WorkSpace workspace;
    QVERIFY(showCentredScene(workspace));
    Scene *scene = workspace.scene();
    GraphicsView *view = workspace.view();
    const QPointF corner = view->mapToScene(QPoint(0, 0));
    const QPointF pos = view->mapToScene(QPoint(view->viewport()->width() - 40, view->viewport()->height() - 40));

    SceneDropHandler handler(scene);
    ElementLabel label(ElementPictures::typePicture(ElementType::And), ElementType::And, "");
    handler.addFromMimeData(label.mimeData(), pos);

    QCOMPARE(scene->elements().size(), 1);
    QVERIFY(scene->sceneRect().contains(scene->elements().constFirst()->sceneBoundingRect()));
    QTest::qWait(0);
    QCOMPARE(view->mapToScene(QPoint(0, 0)), corner);
}

void TestSceneDropHandler::testCloneDropKeepsTheViewStill_data()
{
    QTest::addColumn<Qt::LayoutDirection>("direction");
    QTest::newRow("left to right") << Qt::LeftToRight;
    QTest::newRow("right to left") << Qt::RightToLeft;
}

void TestSceneDropHandler::testCloneDropKeepsTheViewStill()
{
    // A palette drop, then a copy-drag of the element: the copy lands under the cursor, the view where it was
    using namespace TestSceneDropHandlerHelpers;
    QFETCH(Qt::LayoutDirection, direction);
    WorkSpace workspace;
    workspace.setLayoutDirection(direction);
    QVERIFY(showCentredScene(workspace));
    Scene *scene = workspace.scene();
    GraphicsView *view = workspace.view();
    const QPointF corner = view->mapToScene(QPoint(0, 0));

    dropFromPalette(scene, view->mapToScene(QPoint(400, 300)));
    QCOMPARE(scene->elements().size(), 1);
    QTest::qWait(0);
    QCOMPARE(view->mapToScene(QPoint(0, 0)), corner);
    auto *gate = scene->elements().constFirst();

    const QPointF pressPos = gate->sceneBoundingRect().center();
    QByteArray itemData;
    QDataStream stream(&itemData, QIODevice::WriteOnly);
    Serialization::writePandaHeader(stream);
    stream << pressPos << gate->pos();
    Serialization::serialize({gate}, stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    QMimeData cloneData;
    cloneData.setData(MimeType::CloneDrag, itemData);
    const QPointF dropPos = pressPos + QPointF(160, 96);
    sendDragEvent(scene, QEvent::GraphicsSceneDragEnter, &cloneData, pressPos);
    sendDragEvent(scene, QEvent::GraphicsSceneDragMove, &cloneData, dropPos);
    sendDragEvent(scene, QEvent::GraphicsSceneDrop, &cloneData, dropPos);

    QCOMPARE(scene->elements().size(), 2);
    QTest::qWait(0);
    QCOMPARE(view->mapToScene(QPoint(0, 0)), corner);
}
