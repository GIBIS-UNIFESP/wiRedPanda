// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/Scene/TestSceneDropHandler.h"

#include <memory>

#include <QCoreApplication>
#include <QDataStream>
#include <QGraphicsSceneEvent>
#include <QMimeData>
#include <QPointer>
#include <QScrollBar>

#include "App/Core/DragDropPayload.h"
#include "App/Core/MimeTypes.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/ElementLabel.h"
#include "App/Element/GraphicElements/And.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/Scene/GraphicsView.h"
#include "App/Scene/Scene.h"
#include "App/Scene/SceneDropHandler.h"
#include "App/Scene/Workspace.h"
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

/// Drops an And dragged from the palette on \a scene at \a scenePos.
void dropFromPalette(Scene *scene, const QPointF scenePos)
{
    const ElementLabel label(ElementFactory::pixmap(ElementType::And), ElementType::And, "");
    const std::unique_ptr<QMimeData> mimeData(label.mimeData());
    sendDragEvent(scene, QEvent::GraphicsSceneDragEnter, mimeData.get(), scenePos);
    sendDragEvent(scene, QEvent::GraphicsSceneDrop, mimeData.get(), scenePos);
}

} // namespace TestSceneDropHandlerHelpers

void TestSceneDropHandler::testIsSupportedDropFormatRecognizesAllFourMimeTypes()
{
    QMimeData dragDrop;
    dragDrop.setData(MimeType::DragDrop, QByteArray());
    QVERIFY(SceneDropHandler::isSupportedDropFormat(&dragDrop));

    QMimeData dragDropLegacy;
    dragDropLegacy.setData(MimeType::DragDropLegacy, QByteArray());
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

void TestSceneDropHandler::testHandleCloneDragClonesSelectionAtOffsetPosition()
{
    WorkSpace workspace;
    Scene *scene = workspace.scene();
    SceneDropHandler handler(scene);

    // Positions/offset are multiples of the grid snap unit (Constants::gridSize / 2 == 8) so
    // the drop's grid snap doesn't perturb the expected result below.
    auto *gate = new And();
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

    GraphicElement *clone = nullptr;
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

    auto *gate = new And();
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

    const QPixmap pixmap = ElementFactory::pixmap(ElementType::And);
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

    GraphicElement *added = nullptr;
    for (auto *elm : scene->elements()) {
        if (elm->elementType() == ElementType::And) {
            added = elm;
        }
    }
    QVERIFY2(added, "handleNewElementDrop() must add a new And element from the payload");
    QVERIFY2(added->isSelected(), "The newly dropped element must end up selected");
    // setPos() here runs after the element is already in the scene, so
    // GraphicElement::itemChange()'s 8px half-grid snap applies to the raw computed position.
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

    const QPixmap pixmap = ElementFactory::pixmap(ElementType::Or);
    ElementLabel label(pixmap, ElementType::Or, "");
    QMimeData *mimeData = label.mimeData(); // addFromMimeData() takes ownership (deleteLater)

    const QPointF targetPos(96, 96); // grid-aligned, no snap surprise
    handler.addFromMimeData(mimeData, targetPos);

    QCOMPARE(scene->elements().size(), countBefore + 1);

    GraphicElement *added = nullptr;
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

    const QPixmap pixmap = ElementFactory::pixmap(ElementType::Not);
    ElementLabel label(pixmap, ElementType::Not, "");
    QMimeData *mimeData = label.mimeData();

    handler.addFromMimeData(mimeData);

    GraphicElement *added = nullptr;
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

    QVERIFY_THROWS(std::exception, handler.addFromMimeData(mimeData));
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);

    QVERIFY(watcher.isNull());
    QCOMPARE(workspace.scene()->elements().size(), 0);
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
    ElementLabel label(ElementFactory::pixmap(ElementType::And), ElementType::And, "");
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
