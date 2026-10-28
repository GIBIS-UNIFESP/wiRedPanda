// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "MCP/Server/Core/MCPProcessor.h"

#include <iostream>
#include <memory>
#include <string>

#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QJsonDocument>

#include "App/UI/MainWindow.h"
#include "MCP/Server/Core/JsonRpcError.h"
#include "MCP/Server/Core/MCPValidator.h"
#include "MCP/Server/Handlers/BaseHandler.h"
#include "MCP/Server/Handlers/ConnectionHandler.h"
#include "MCP/Server/Handlers/ElementHandler.h"
#include "MCP/Server/Handlers/FileHandler.h"
#include "MCP/Server/Handlers/HistoryHandler.h"
#include "MCP/Server/Handlers/ICHandler.h"
#include "MCP/Server/Handlers/ServerInfoHandler.h"
#include "MCP/Server/Handlers/SimulationHandler.h"
#include "MCP/Server/Handlers/ThemeHandler.h"

#ifdef Q_OS_WIN
#  include <windows.h>
#else
#  include <cerrno>
#  include <fcntl.h>
#  include <unistd.h>

#  include <QSocketNotifier>
#endif

#ifdef Q_OS_WIN
// StdinReader implementation (Windows only — see header).
StdinReader::StdinReader(int capacity, QObject *parent)
    : QThread(parent)
    , m_slots(capacity)
{
}

void StdinReader::requestStop()
{
    m_stopRequested = true;
}

void StdinReader::releaseSlot()
{
    m_slots.release();
}

bool StdinReader::waitForSlot()
{
    // Wakes every 50 ms to see a stop request, so stopProcessing never waits on a reader parked here.
    while (!m_stopRequested) {
        if (m_slots.tryAcquire(1, 50)) {
            return true;
        }
    }
    return false;
}

void StdinReader::run()
{
    // Blocks reading one character at a time; MCPProcessor::stopProcessing closes the
    // stdin handle to unblock it, so the loop exits on EOF without QThread::terminate().
    // A manual char loop (rather than std::getline, which has no length bound) lets a
    // line past MCPProcessor::kMaxStdinLineBytes be dropped instead of growing std::string without limit.
    std::string line;
    while (!m_stopRequested) {
        line.clear();
        bool overflowed = false;
        int ch = std::char_traits<char>::eof();

        while (!m_stopRequested) {
            ch = std::cin.get();
            if (ch == std::char_traits<char>::eof() || ch == '\n') {
                break;
            }
            if (static_cast<qint64>(line.size()) < MCPProcessor::kMaxStdinLineBytes) {
                line.push_back(static_cast<char>(ch));
            } else {
                overflowed = true; // keep draining this line without growing it further
            }
        }

        if (std::cin.eof() && line.empty() && !overflowed) {
            break; // clean EOF, nothing pending
        }

        if (overflowed) {
            qWarning() << "MCPProcessor: stdin line exceeds" << MCPProcessor::kMaxStdinLineBytes << "bytes with no newline — dropping it";
        } else if (!line.empty() && waitForSlot()) {
            // The main thread's queue holds at most kMaxPendingStdinLines: a line waits here for a free slot
            emit dataReceived(QString::fromStdString(line));
        }

        if (ch == std::char_traits<char>::eof()) {
            break;
        }
    }
}
#endif

MCPProcessor::MCPProcessor(MainWindow *mainWindow, QObject *parent)
    : QObject(parent)
    , m_mainWindow(mainWindow)
    , m_validator(std::make_unique<MCPValidator>(QDir(QCoreApplication::applicationDirPath()).absoluteFilePath("schema-mcp.json")))
    , m_stdout(stdout)
    , m_serverInfoHandler(std::make_unique<ServerInfoHandler>(mainWindow, m_validator.get()))
    , m_fileHandler(std::make_unique<FileHandler>(mainWindow, m_validator.get()))
    , m_elementHandler(std::make_unique<ElementHandler>(mainWindow, m_validator.get()))
    , m_connectionHandler(std::make_unique<ConnectionHandler>(mainWindow, m_validator.get()))
    , m_simulationHandler(std::make_unique<SimulationHandler>(mainWindow, m_validator.get()))
    , m_icHandler(std::make_unique<ICHandler>(mainWindow, m_validator.get()))
    , m_historyHandler(std::make_unique<HistoryHandler>(mainWindow, m_validator.get()))
    , m_themeHandler(std::make_unique<ThemeHandler>(mainWindow, m_validator.get()))
{
    // Build the method → handler dispatch map
    const auto addRoutes = [&](BaseHandler *handler, const QStringList &methods) {
        for (const auto &method : methods) {
            m_dispatchMap.insert(method, handler);
        }
    };
    addRoutes(m_serverInfoHandler.get(), {"get_server_info", "list_commands", "describe_command"});
    addRoutes(m_fileHandler.get(), {
        "load_circuit", "save_circuit", "new_circuit", "close_circuit",
        "get_tab_count", "export_image",
        "export_arduino", "export_systemverilog"
    });
    addRoutes(m_elementHandler.get(), {
        "create_element", "delete_element", "list_elements", "move_element",
        "set_element_properties", "set_input_value", "get_output_value",
        "rotate_element", "flip_element", "update_element",
        "change_input_size", "change_output_size",
        "toggle_truth_table_output", "morph_element"
    });
    addRoutes(m_connectionHandler.get(), {
        "connect_elements", "disconnect_elements", "list_connections", "split_connection"
    });
    addRoutes(m_simulationHandler.get(), {
        "simulation_control", "create_waveform", "export_waveform"
    });
    addRoutes(m_icHandler.get(), {
        "create_ic", "instantiate_ic", "list_ics",
        "embed_ic", "extract_ic"
    });
    addRoutes(m_historyHandler.get(), {
        "undo", "redo", "get_undo_stack"
    });
    addRoutes(m_themeHandler.get(), {
        "get_theme", "set_theme", "get_effective_theme"
    });

    if (!m_validator->isSchemaLoaded()) {
        qWarning() << "MCP schema not loaded — all requests will be rejected";
    }
}

MCPProcessor::~MCPProcessor()
{
    stopProcessing();
    // Smart pointers automatically clean up handlers and validator
}

void MCPProcessor::startProcessing()
{
    // Start processing without sending automatic messages - follow MCP protocol.
#ifdef Q_OS_WIN
    m_stdinReader = new StdinReader(static_cast<int>(kMaxPendingStdinLines), this);
    connect(m_stdinReader, &StdinReader::dataReceived, this, [this](const QString &line) { enqueueLines({line}); });
    // EOF (client closed stdin) ends the thread — shut the processor down once its lines are handled.
    connect(m_stdinReader, &StdinReader::finished, this, &MCPProcessor::finishInput);
    m_stdinReader->start();
#else
    // Event-driven, no thread: watch stdin in the main event loop. The fd is
    // made non-blocking so onStdinReadable() can drain it without ever parking.
    const int fd = ::fileno(stdin);
    const int flags = ::fcntl(fd, F_GETFL, 0);
    if (flags != -1) {
        ::fcntl(fd, F_SETFL, flags | O_NONBLOCK);
    }
    m_stdinNotifier = new QSocketNotifier(fd, QSocketNotifier::Read, this);
    connect(m_stdinNotifier, &QSocketNotifier::activated, this, &MCPProcessor::onStdinReadable);
    m_stdinNotifier->setEnabled(true);
#endif
}

void MCPProcessor::stopProcessing()
{
#ifdef Q_OS_WIN
    if (m_stdinReader && m_stdinReader->isRunning()) {
        m_stdinReader->requestStop();
        // Close the stdin handle to unblock the thread parked in getline so it
        // returns on EOF — no QThread::terminate() (which leaks locks/state).
        CloseHandle(GetStdHandle(STD_INPUT_HANDLE));
        m_stdinReader->wait();
    }
#else
    m_stdinPausedForQueue = false;
    if (m_stdinNotifier) {
        m_stdinNotifier->setEnabled(false);
    }
#endif
}

void MCPProcessor::quitApplication()
{
    if (m_mainWindow) {
        m_mainWindow->markClientDisconnected();
    }
    QCoreApplication::quit();
}

#ifndef Q_OS_WIN
void MCPProcessor::onStdinReadable()
{
    char buffer[4096];
    for (;;) {
        const ssize_t bytesRead = ::read(::fileno(stdin), buffer, sizeof(buffer));

        if (bytesRead > 0) {
            const QByteArray chunk(buffer, static_cast<qsizetype>(bytesRead));
            enqueueLines(extractStdinLines(m_stdinBuffer, chunk));
            if (m_pendingLines.size() >= kMaxPendingStdinLines) {
                // The queue is full: stop watching stdin, so the client's writes wait in its
                // pipe until the queue drains
                m_stdinPausedForQueue = true;
                m_stdinNotifier->setEnabled(false);
                return;
            }
            continue; // drain whatever else is buffered before yielding
        }

        if (bytesRead == 0) {
            // EOF: the client closed stdin — shut the processor down once its lines are handled.
            m_stdinNotifier->setEnabled(false);
            finishInput();
            return;
        }

        // bytesRead < 0
#if defined(EWOULDBLOCK) && (EWOULDBLOCK != EAGAIN)
        if (errno == EAGAIN || errno == EWOULDBLOCK) {
#else
        if (errno == EAGAIN) { // EWOULDBLOCK == EAGAIN on this platform
#endif
            return; // no more data right now; wait for the next activation
        }
        if (errno == EINTR) {
            continue; // interrupted by a signal; retry
        }
        // Unrecoverable read error: stop watching and quit once the lines read are handled.
        m_stdinNotifier->setEnabled(false);
        finishInput();
        return;
    }
}
#endif

QStringList MCPProcessor::extractStdinLines(QByteArray &buffer, const QByteArray &data)
{
    buffer.append(data);

    QStringList lines;
    qsizetype newline;
    while ((newline = buffer.indexOf('\n')) != -1) {
        lines.append(QString::fromUtf8(buffer.left(newline)));
        buffer.remove(0, newline + 1);
    }

    // A client that never sends '\n' would otherwise grow the buffer without bound —
    // stdin is not a trusted channel in --mcp/--mcp-gui mode.
    if (buffer.size() > kMaxStdinLineBytes) {
        qWarning() << "MCPProcessor: stdin line exceeds" << kMaxStdinLineBytes << "bytes with no newline — dropping it";
        buffer.clear();
    }

    return lines;
}

void MCPProcessor::enqueueLines(const QStringList &lines)
{
    m_pendingLines.append(lines);
    if (!m_nextLineQueued && !m_pendingLines.isEmpty()) {
        m_nextLineQueued = true;
        // Posted while Qt delivers posted events, this one waits for the next pass, after the timers and the work
        // Qt queued for the previous request.
        QMetaObject::invokeMethod(this, &MCPProcessor::processNextLine, Qt::QueuedConnection);
    }
}

void MCPProcessor::processNextLine()
{
    m_nextLineQueued = false;
    if (!m_pendingLines.isEmpty()) {
        processIncomingData(m_pendingLines.takeFirst());
#ifdef Q_OS_WIN
        if (m_stdinReader) {
            m_stdinReader->releaseSlot();
        }
#endif
    }
#ifndef Q_OS_WIN
    if (m_stdinPausedForQueue && m_pendingLines.size() <= kMaxPendingStdinLines / 2) {
        m_stdinPausedForQueue = false;
        m_stdinNotifier->setEnabled(true);
    }
#endif
    if (!m_pendingLines.isEmpty()) {
        enqueueLines({});
    } else if (m_inputFinished) {
        quitApplication();
    }
}

void MCPProcessor::finishInput()
{
    m_inputFinished = true;
    if (!m_nextLineQueued && m_pendingLines.isEmpty()) {
        quitApplication();
    }
}

void MCPProcessor::processIncomingData(const QString &line)
{
    // Process the line received from the stdin reader thread
    QString trimmedLine = line.trimmed();
    if (!trimmedLine.isEmpty()) {
        processCommand(trimmedLine);
    }
}

void MCPProcessor::processCommand(const QString &line)
{
    // Parse JSON command
    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(line.toUtf8(), &parseError);

    if (parseError.error != QJsonParseError::NoError) {
        sendResponse(m_serverInfoHandler->createErrorResponse(QString("Invalid JSON: %1").arg(parseError.errorString()),
                                                              QJsonValue(), JsonRpcError::ParseError));
        return;
    }

    QJsonObject request = doc.object();

    // Extract request ID early for proper JSON-RPC 2.0 error responses
    QJsonValue requestId = request.value("id");

    // JSON-RPC 2.0 format validation
    QString jsonrpc = request.value("jsonrpc").toString();
    if (jsonrpc != "2.0") {
        sendResponse(m_serverInfoHandler->createErrorResponse("Invalid or missing jsonrpc version",
                                                              requestId, JsonRpcError::InvalidRequest));
        return;
    }

    // Schema validation
    if (m_validator) {
        ValidationResult validationResult = m_validator->validateCommand(request);
        if (!validationResult.isValid) {
            QString detailedError = validationResult.errorMessage;

            if (!validationResult.errorPath.isEmpty()) {
                detailedError += QString(" (at path: %1)").arg(validationResult.errorPath);
            }

            sendResponse(m_serverInfoHandler->createErrorResponse(QString("Schema validation failed: %1").arg(detailedError),
                                                                  requestId, JsonRpcError::InvalidParams));
            return;
        }
    }

    QString method = request.value("method").toString();
    QJsonObject params = request.value("params").toObject();

    // Route command to appropriate handler using delegation pattern
    QJsonObject response;

    try {
        if (auto *handler = m_dispatchMap.value(method)) {
            response = handler->handleCommand(method, params, requestId);
        } else {
            // Unreachable via any schema-validated command: the constructor's addRoutes()
            // calls register exactly the 43 method names schema-mcp.json's
            // "commands.properties" defines (verified by direct comparison of both lists,
            // not assumed), and any *other* method name already fails schema validation
            // above with InvalidParams before ever reaching this dispatch. Kept as a
            // belt-and-suspenders guard against the two lists drifting apart.
            response = m_serverInfoHandler->createErrorResponse(QString("Unknown method: %1").arg(method), // LCOV_EXCL_LINE
                                                                requestId, JsonRpcError::MethodNotFound); // LCOV_EXCL_LINE
        }
    } catch (const std::exception &e) {
        response = m_serverInfoHandler->createErrorResponse(QString("Internal error: %1").arg(e.what()),
                                                            requestId, JsonRpcError::InternalError);
    } catch (...) {
        response = m_serverInfoHandler->createErrorResponse("Internal error: unknown exception",
                                                            requestId, JsonRpcError::InternalError);
    }

    // Validate and send response
    if (m_validator) {
        ValidationResult validationResult = m_validator->validateResponse(response, method);
        if (!validationResult.isValid) {
            QString detailedError = validationResult.errorMessage;
            if (!validationResult.errorPath.isEmpty()) {
                detailedError += QString(" (at path: %1)").arg(validationResult.errorPath);
            }
            QJsonObject errorResponse = m_serverInfoHandler->createErrorResponse(QString("Internal validation error: %1").arg(detailedError),
                                                                                  requestId, JsonRpcError::InternalError);
            sendResponse(errorResponse);
            return;
        }
    }

    sendResponse(response);
}

void MCPProcessor::sendResponse(const QJsonObject &response)
{
    QJsonDocument doc(response);
    QByteArray data = doc.toJson(QJsonDocument::Compact);
    m_stdout << QString::fromUtf8(data) << Qt::endl;
    m_stdout.flush();
}
