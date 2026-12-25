// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "Tests/Unit/MCP/TestFileHandler.h"

#include <QCoreApplication>
#include <QDataStream>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QTest>

#include "App/Element/ElementFactory.h"
#include "App/Element/WirelessNode.h"
#include "App/IO/Serialization.h"
#include "App/Scene/Commands.h"
#include "App/Scene/Scene.h"
#include "App/Scene/Workspace.h"
#include "App/UI/MainWindow.h"
#include "MCP/Server/Core/JsonRpcError.h"
#include "MCP/Server/Core/MCPValidator.h"
#include "MCP/Server/Handlers/FileHandler.h"
#include "Tests/Common/Goldens.h"

namespace {

void addAndGate(Scene *scene)
{
    scene->receiveCommand(new AddItemsCommand({ElementFactory::buildElement(ElementType::And)}, scene));
}

} // namespace

void TestFileHandler::testHandleLoadCircuitRejectsMissingFilename()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);

    const QJsonObject response = handler.handleCommand("load_circuit", {}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::InvalidParams);
}

void TestFileHandler::testHandleLoadCircuitRejectsEmptyFilename()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);

    const QJsonObject response = handler.handleCommand("load_circuit", {{"filename", ""}}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::InvalidParams);
}

void TestFileHandler::testHandleLoadCircuitRejectsNoMainWindow()
{
    FileHandler handler(nullptr, nullptr);

    const QJsonObject response = handler.handleCommand("load_circuit", {{"filename", "x.panda"}}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::InternalError);
}

void TestFileHandler::testHandleLoadCircuitLoadsRealFile()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);
    addAndGate(window.currentTab()->scene());

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("circuit.panda");
    QVERIFY(handler.handleCommand("save_circuit", {{"filename", path}}, 1).contains("result"));

    const QJsonObject response = handler.handleCommand("load_circuit", {{"filename", path}}, 1);
    QVERIFY2(response.contains("result"), qPrintable(QJsonDocument(response).toJson()));
    QVERIFY(!response["result"].toObject().contains("duplicate_tx_labels"));
    MCPValidator validator(QDir(QCoreApplication::applicationDirPath()).absoluteFilePath("schema-mcp.json"));
    const ValidationResult valid = validator.validateResponse(response, "load_circuit");
    QVERIFY2(valid.isValid, qPrintable(valid.errorMessage));
}

void TestFileHandler::testHandleLoadCircuitNamesDuplicateTxLabels()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("circuit.panda");
    {
        // Written from its own workspace: a save from the window that loads it would leave that window's tab on
        // the path, and loadPandaFile would switch to that tab without reading the file
        WorkSpace workspace;
        for (const QString &label : QStringList{"b", "a", "b", "a"}) {
            auto *node = ElementFactory::buildElement(ElementType::Node);
            WirelessNode::setMode(*node, WirelessMode::Tx);
            node->setLabel(label);
            workspace.scene()->addItem(node);
        }
        QCOMPARE(workspace.save(path), WorkSpace::SaveOutcome::Saved);
    }

    MainWindow window;
    FileHandler handler(&window, nullptr);
    auto *tabs = window.findChild<QTabWidget *>();
    QVERIFY(tabs);
    const int countBefore = tabs->count();

    // The file opens in a new tab with its four Tx nodes, and the answer names each channel it gives more than one Tx
    const QJsonObject response = handler.handleCommand("load_circuit", {{"filename", path}}, 1);
    QVERIFY2(response.contains("result"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(tabs->count(), countBefore + 1);
    QCOMPARE(window.currentTab()->scene()->elements().size(), 4);
    QCOMPARE(response["result"].toObject()["duplicate_tx_labels"].toArray(), QJsonArray({"a", "b"}));
    MCPValidator validator(QDir(QCoreApplication::applicationDirPath()).absoluteFilePath("schema-mcp.json"));
    const ValidationResult valid = validator.validateResponse(response, "load_circuit");
    QVERIFY2(valid.isValid, qPrintable(valid.errorMessage));
}

void TestFileHandler::testHandleSaveCircuitRejectsMissingFilename()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);

    const QJsonObject response = handler.handleCommand("save_circuit", {}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::InvalidParams);
}

void TestFileHandler::testHandleSaveCircuitRejectsEmptyFilename()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);

    const QJsonObject response = handler.handleCommand("save_circuit", {{"filename", ""}}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::InvalidParams);
}

void TestFileHandler::testHandleSaveCircuitRejectsWrongExtension()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);

    const QJsonObject response = handler.handleCommand("save_circuit", {{"filename", "circuit.txt"}}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::ValidationError);
}

void TestFileHandler::testHandleSaveCircuitRejectsNoMainWindow()
{
    FileHandler handler(nullptr, nullptr);

    const QJsonObject response = handler.handleCommand("save_circuit", {{"filename", "x.panda"}}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::InternalError);
}

void TestFileHandler::testHandleSaveCircuitSavesRealFile()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);
    addAndGate(window.currentTab()->scene());

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("circuit.panda");

    const QJsonObject response = handler.handleCommand("save_circuit", {{"filename", path}}, 1);
    QVERIFY2(response.contains("result"), qPrintable(QJsonDocument(response).toJson()));
    QVERIFY(QFile::exists(path));
    QVERIFY(QFileInfo(path).size() > 0);
}

void TestFileHandler::testHandleSaveCircuitReportsARefusedSave()
{
    // A circuit from a newer version is never saved: the client is told so, and no file is written
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString newer = dir.filePath("newer.panda");
    {
        QByteArray payload;
        QDataStream payloadStream(&payload, QIODevice::WriteOnly);
        payloadStream.setVersion(QDataStream::Qt_5_12);
        payloadStream << QMap<QString, QVariant>();

        QFile file(newer);
        QVERIFY(file.open(QIODevice::WriteOnly));
        QDataStream stream(&file);
        stream.setVersion(QDataStream::Qt_5_12);
        stream << Serialization::MAGIC_HEADER_CIRCUIT;
        stream << quint32(1) << 999; // QVersionNumber(999)
        Serialization::writePayload(stream, payload);
    }

    MainWindow window;
    FileHandler handler(&window, nullptr);
    QVERIFY(handler.handleCommand("load_circuit", {{"filename", newer}}, 1).contains("result"));
    QVERIFY(window.currentTab()->isFromNewerVersion());

    const QString path = dir.filePath("copy.panda");
    const QJsonObject response = handler.handleCommand("save_circuit", {{"filename", path}}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::FileError);
    QVERIFY(!QFile::exists(path));
}

void TestFileHandler::testHandleNewCircuitRejectsNoMainWindow()
{
    FileHandler handler(nullptr, nullptr);

    const QJsonObject response = handler.handleCommand("new_circuit", {}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::InternalError);
}

void TestFileHandler::testHandleNewCircuitCreatesRealTab()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);
    auto *tabs = window.findChild<QTabWidget *>();
    QVERIFY(tabs);
    const int countBefore = tabs->count();

    const QJsonObject response = handler.handleCommand("new_circuit", {}, 1);
    QVERIFY2(response.contains("result"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(tabs->count(), countBefore + 1);
}

void TestFileHandler::testHandleCloseCircuitRejectsNoMainWindow()
{
    FileHandler handler(nullptr, nullptr);

    const QJsonObject response = handler.handleCommand("close_circuit", {}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::InternalError);
}

void TestFileHandler::testHandleCloseCircuitRejectsNoTabs()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);
    auto *tabs = window.findChild<QTabWidget *>();
    QVERIFY(tabs);
    emit tabs->tabCloseRequested(0);
    QCOMPARE(tabs->count(), 0);

    const QJsonObject response = handler.handleCommand("close_circuit", {}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::OperationFailed);
}

void TestFileHandler::testHandleCloseCircuitClosesRealTab()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);
    auto *tabs = window.findChild<QTabWidget *>();
    QVERIFY(tabs);
    QCOMPARE(tabs->count(), 1);

    const QJsonObject response = handler.handleCommand("close_circuit", {}, 1);
    QVERIFY2(response.contains("result"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(tabs->count(), 0);
}

void TestFileHandler::testHandleGetTabCountRejectsNoMainWindow()
{
    FileHandler handler(nullptr, nullptr);

    const QJsonObject response = handler.handleCommand("get_tab_count", {}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::InternalError);
}

void TestFileHandler::testHandleGetTabCountReturnsRealCount()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);
    window.createNewTab();
    window.createNewTab();

    const QJsonObject response = handler.handleCommand("get_tab_count", {}, 1);
    QVERIFY2(response.contains("result"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["result"].toObject()["tab_count"].toInt(), 3);
}

void TestFileHandler::testHandleExportImageRejectsMissingParams()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);

    const QJsonObject response = handler.handleCommand("export_image", {}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::InvalidParams);
}

void TestFileHandler::testHandleExportImageRejectsEmptyFilenameOrFormat()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);

    QCOMPARE(handler.handleCommand("export_image", {{"filename", ""}, {"format", "png"}}, 1)["error"].toObject()["code"].toInt(),
             JsonRpcError::InvalidParams);
    QCOMPARE(handler.handleCommand("export_image", {{"filename", "x.png"}, {"format", ""}}, 1)["error"].toObject()["code"].toInt(),
             JsonRpcError::InvalidParams);
}

void TestFileHandler::testHandleExportImageRejectsNoScene()
{
    MainWindow window;
    auto *tabs = window.findChild<QTabWidget *>();
    QVERIFY(tabs);
    emit tabs->tabCloseRequested(0);
    QVERIFY(!window.currentTab());

    FileHandler handler(&window, nullptr);
    const QJsonObject response = handler.handleCommand("export_image", {{"filename", "x.png"}, {"format", "png"}}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::SceneNotAvailable);
}

void TestFileHandler::testHandleExportImageRejectsEmptyCircuit()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const auto expectRefused = [&handler](const QString &path) {
        const QJsonObject response = handler.handleCommand("export_image", {{"filename", path}, {"format", "png"}}, 1);
        QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
        QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::OperationFailed);
        QVERIFY(!QFile::exists(path));
    };

    // The rubber-band selection item is in the scene from the start, empty at the origin; it is not circuit
    expectRefused(dir.filePath("new.png"));
    if (QTest::currentTestFailed()) {
        return;
    }

    // A rubber band dragged over empty space leaves its rectangle on the hidden selection item
    TestUtils::ScenePointer pointer(window.currentTab()->scene());
    pointer.drag(QPointF(100, 100), QPointF(300, 250));
    expectRefused(dir.filePath("dragged.png"));
}

void TestFileHandler::testHandleExportImageRejectsUnsupportedFormat()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);
    addAndGate(window.currentTab()->scene());

    const QJsonObject response = handler.handleCommand("export_image", {{"filename", "x.xyz"}, {"format", "xyz"}}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::ValidationError);
}

void TestFileHandler::testHandleExportImageExportsRealPng()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);
    addAndGate(window.currentTab()->scene());

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("circuit.png");

    const QJsonObject response = handler.handleCommand("export_image", {{"filename", path}, {"format", "png"}}, 1);
    QVERIFY2(response.contains("result"), qPrintable(QJsonDocument(response).toJson()));
    QVERIFY(QFile::exists(path));
    QVERIFY(QFileInfo(path).size() > 0);
}

void TestFileHandler::testHandleExportImageExportsRealSvg()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);
    addAndGate(window.currentTab()->scene());

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("circuit.svg");

    const QJsonObject response = handler.handleCommand("export_image", {{"filename", path}, {"format", "svg"}}, 1);
    QVERIFY2(response.contains("result"), qPrintable(QJsonDocument(response).toJson()));
    QVERIFY(QFile::exists(path));
    QVERIFY(QFileInfo(path).size() > 0);
}

void TestFileHandler::testHandleExportImageSvgOfAnElementFarAwayKeepsItsSize()
{
    // Elements placed far apart give a circuit extent past int's range. The SVG's nominal size is bounded before it
    // becomes an int; without the bound, the export writes an SVG with no width or height attribute.
    MainWindow window;
    FileHandler handler(&window, nullptr);
    addAndGate(window.currentTab()->scene());
    auto *gate = ElementFactory::buildElement(ElementType::And);
    gate->setPos(3.0e9, 3.0e9);
    window.currentTab()->scene()->addItem(gate);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("far.svg");

    const QJsonObject response = handler.handleCommand("export_image", {{"filename", path}, {"format", "svg"}}, 1);
    QVERIFY2(response.contains("result"), qPrintable(QJsonDocument(response).toJson()));

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly));
    const QString text = QString::fromUtf8(file.readAll());
    for (const QString &side : QStringList{"width", "height"}) {
        const auto match = QRegularExpression(QString("<svg[^>]*\\s%1=\"(-?[0-9.]+)").arg(side)).match(text);
        QVERIFY2(match.hasMatch(), qPrintable(side + " missing: " + text.left(300)));
        QVERIFY(match.captured(1).toDouble() > 0);
    }
}

void TestFileHandler::testHandleExportImageExportsRealPdf()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);
    addAndGate(window.currentTab()->scene());

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("circuit.pdf");

    const QJsonObject response = handler.handleCommand("export_image", {{"filename", path}, {"format", "pdf"}}, 1);
    QVERIFY2(response.contains("result"), qPrintable(QJsonDocument(response).toJson()));
    QVERIFY(QFile::exists(path));
    QVERIFY(QFileInfo(path).size() > 0);
}

void TestFileHandler::testHandleExportImageRejectsSvgOpenFailure()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);
    addAndGate(window.currentTab()->scene());

    // The device's error is the platform's own wording
    QTest::ignoreMessage(QtWarningMsg,
                         QRegularExpression("^QSvgPaintEngine::begin\\(\\), could not open output device: '.+'$"));
    QTest::ignoreMessage(QtWarningMsg, "QPainter::begin(): Returned false");
    const QJsonObject response = handler.handleCommand("export_image", {{"filename", "/nonexistent/directory/x.svg"}, {"format", "svg"}}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::FileError);
}

void TestFileHandler::testHandleExportImageRejectsSvgWriteFailure()
{
#ifdef Q_OS_WIN
    QSKIP("/dev/null is a Unix device special file; Windows has no equivalent path");
#else
    // /dev/null is genuinely openable for writing (painter.isActive() succeeds), but reports
    // size() == 0 afterward -- a real way to make the post-write existence/size check fail
    // without needing a contrived disk-full condition.
    MainWindow window;
    FileHandler handler(&window, nullptr);
    addAndGate(window.currentTab()->scene());

    const QJsonObject response = handler.handleCommand("export_image", {{"filename", "/dev/null"}, {"format", "svg"}}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::FileError);
#endif
}

void TestFileHandler::testHandleExportImageRejectsPdfOpenFailure()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);
    addAndGate(window.currentTab()->scene());

    QTest::ignoreMessage(QtWarningMsg, "QPainter::begin(): Returned false");
    const QJsonObject response = handler.handleCommand("export_image", {{"filename", "/nonexistent/directory/x.pdf"}, {"format", "pdf"}}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::FileError);
}

void TestFileHandler::testHandleExportImageRejectsPngSaveFailure()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);
    addAndGate(window.currentTab()->scene());

    const QJsonObject response = handler.handleCommand("export_image", {{"filename", "/nonexistent/directory/x.png"}, {"format", "png"}}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::FileError);
}

void TestFileHandler::testHandleExportArduinoRejectsMissingFilename()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);

    const QJsonObject response = handler.handleCommand("export_arduino", {}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::InvalidParams);
}

void TestFileHandler::testHandleExportArduinoRejectsEmptyFilename()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);

    const QJsonObject response = handler.handleCommand("export_arduino", {{"filename", ""}}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::InvalidParams);
}

void TestFileHandler::testHandleExportArduinoRejectsNoMainWindow()
{
    FileHandler handler(nullptr, nullptr);

    const QJsonObject response = handler.handleCommand("export_arduino", {{"filename", "x.ino"}}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::InternalError);
}

void TestFileHandler::testHandleExportArduinoExportsRealFile()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);
    auto *scene = window.currentTab()->scene();
    auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *led = ElementFactory::buildElement(ElementType::Led);
    scene->receiveCommand(new AddItemsCommand({sw, led}, scene));

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("circuit.ino");

    const QJsonObject response = handler.handleCommand("export_arduino", {{"filename", path}}, 1);
    QVERIFY2(response.contains("result"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["result"].toObject()["format"].toString(), QStringLiteral("arduino"));
    QVERIFY(QFile::exists(path));
    QVERIFY(QFileInfo(path).size() > 0);
}

void TestFileHandler::testHandleExportSystemVerilogRejectsMissingFilename()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);

    const QJsonObject response = handler.handleCommand("export_systemverilog", {}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::InvalidParams);
}

void TestFileHandler::testHandleExportSystemVerilogRejectsEmptyFilename()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);

    const QJsonObject response = handler.handleCommand("export_systemverilog", {{"filename", ""}}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::InvalidParams);
}

void TestFileHandler::testHandleExportSystemVerilogRejectsNoMainWindow()
{
    FileHandler handler(nullptr, nullptr);

    const QJsonObject response = handler.handleCommand("export_systemverilog", {{"filename", "x.sv"}}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::InternalError);
}

void TestFileHandler::testHandleExportSystemVerilogExportsRealFile()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);
    auto *scene = window.currentTab()->scene();
    auto *sw = ElementFactory::buildElement(ElementType::InputSwitch);
    auto *led = ElementFactory::buildElement(ElementType::Led);
    scene->receiveCommand(new AddItemsCommand({sw, led}, scene));

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath("circuit.sv");

    const QJsonObject response = handler.handleCommand("export_systemverilog", {{"filename", path}}, 1);
    QVERIFY2(response.contains("result"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["result"].toObject()["format"].toString(), QStringLiteral("systemverilog"));
    QVERIFY(QFile::exists(path));
    QVERIFY(QFileInfo(path).size() > 0);
}

void TestFileHandler::testHandleCommandRejectsUnknownCommand()
{
    MainWindow window;
    FileHandler handler(&window, nullptr);

    const QJsonObject response = handler.handleCommand("totally_made_up", {}, 1);
    QVERIFY2(response.contains("error"), qPrintable(QJsonDocument(response).toJson()));
    QCOMPARE(response["error"].toObject()["code"].toInt(), JsonRpcError::MethodNotFound);
}
