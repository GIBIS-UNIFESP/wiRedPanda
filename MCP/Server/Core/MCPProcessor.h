// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <atomic>
#include <memory>

#include <QBuffer>
#include <QByteArray>
#include <QHash>
#include <QJsonDocument>
#include <QJsonObject>
#include <QObject>
#include <QSemaphore>
#include <QStringList>
#include <QTextStream>
#include <QThread>
#include <QTimer>

class BaseHandler;
class ConnectionHandler;
class ElementHandler;
class FileHandler;
class HistoryHandler;
class ICHandler;
class MCPValidator;
class MainWindow;
class QSocketNotifier;
class ServerInfoHandler;
class SimulationHandler;
class ThemeHandler;

#ifdef Q_OS_WIN
/**
 * \class StdinReader
 * \brief Background thread for blocking stdin reading (Windows only).
 *
 * Windows console/pipe stdin cannot be watched by QSocketNotifier, so on
 * Windows a dedicated thread blocks in std::getline and emits a line at a
 * time. On stop, MCPProcessor closes the stdin handle to unblock the parked
 * read so run() returns cleanly (no QThread::terminate()). POSIX uses a
 * main-thread QSocketNotifier instead and does not build this class.
 */
class StdinReader : public QThread
{
    Q_OBJECT

public:
    /// \a capacity is the most lines the reader may emit before the main thread takes one off its queue.
    explicit StdinReader(int capacity, QObject *parent = nullptr);
    void requestStop();
    /// Gives back one slot, called on the main thread as it takes a line off its queue.
    void releaseSlot();

protected:
    void run() override;

signals:
    void dataReceived(const QString &line);

private:
    /// Waits for a slot; false once a stop is requested first.
    bool waitForSlot();

    std::atomic<bool> m_stopRequested{false};
    QSemaphore m_slots;
};
#endif

/**
 * \class MCPProcessor
 * \brief Model Context Protocol processor for wiRedPanda
 *
 * Provides simple, elegant programmatic control of circuit design and simulation
 * through stdin/stdout JSON command processing. stdin is read event-driven: a
 * main-thread QSocketNotifier on POSIX, a dedicated StdinReader thread on
 * Windows. A closed stdin (EOF) shuts the processor down cleanly.
 */
class MCPProcessor : public QObject
{
    Q_OBJECT

public:
    explicit MCPProcessor(MainWindow *mainWindow, QObject *parent = nullptr);
    ~MCPProcessor();

    void startProcessing();
    void stopProcessing();

    /// Maximum bytes buffered while waiting for a newline-terminated JSON-RPC command — see
    /// extractStdinLines(). Public so tests can reference the real limit instead of a
    /// duplicated magic number.
    static constexpr qint64 kMaxStdinLineBytes = 16 * 1024 * 1024; // 16 MB

    /// Lines queued from stdin before reading pauses, so a client that writes faster than it reads responses blocks in
    /// its own pipe instead of growing this process's queue. Reading resumes once the queue is down to half of this.
    static constexpr qsizetype kMaxPendingStdinLines = 256;

    /// Appends \a data to \a buffer and returns every complete ('\n'-terminated) line found,
    /// removing them from \a buffer. If more than kMaxStdinLineBytes accumulates with no
    /// newline, clears \a buffer instead of growing it without bound — stdin is not a trusted
    /// channel in --mcp/--mcp-gui mode (any local process that can pipe into wiRedPanda's
    /// stdin can write it). A pure static method, independent of any live file descriptor, so
    /// the buffering/cap logic is directly unit-testable.
    static QStringList extractStdinLines(QByteArray &buffer, const QByteArray &data);

private slots:
    void processIncomingData(const QString &line);
#ifndef Q_OS_WIN
    /// QSocketNotifier::activated handler: drains stdin, dispatches whole lines.
    void onStdinReadable();
#endif

private:
    friend class TestMCPProcessor;

    /// Queues \a lines and handles them one per pass of the event loop, so the work Qt defers to
    /// the next pass (an added item's polish and indexing, a view's update) runs between two
    /// requests as it does between two user actions.
    void enqueueLines(const QStringList &lines);
    void processNextLine();
    /// The client closed its end: quits once every queued line has been handled.
    void finishInput();

    void processCommand(const QString &line);
    void sendResponse(const QJsonObject &response);
    /// The client is gone: marks the main window disconnected, then quits the application.
    void quitApplication();

    MainWindow *m_mainWindow;
    std::unique_ptr<MCPValidator> m_validator;
    QTextStream m_stdout;
    QStringList m_pendingLines;
    bool m_nextLineQueued = false;
    bool m_inputFinished = false;
#ifdef Q_OS_WIN
    StdinReader *m_stdinReader = nullptr;
#else
    QSocketNotifier *m_stdinNotifier = nullptr;
    QByteArray m_stdinBuffer;
    /// Set while stdin is unwatched because the queue reached kMaxPendingStdinLines; cleared when reading resumes.
    bool m_stdinPausedForQueue = false;
#endif

    // Specialized handlers for different command domains
    std::unique_ptr<ServerInfoHandler> m_serverInfoHandler;
    std::unique_ptr<FileHandler> m_fileHandler;
    std::unique_ptr<ElementHandler> m_elementHandler;
    std::unique_ptr<ConnectionHandler> m_connectionHandler;
    std::unique_ptr<SimulationHandler> m_simulationHandler;
    std::unique_ptr<ICHandler> m_icHandler;
    std::unique_ptr<HistoryHandler> m_historyHandler;
    std::unique_ptr<ThemeHandler> m_themeHandler;

    /// Maps each MCP method name to the handler responsible for it.
    QHash<QString, BaseHandler *> m_dispatchMap;
};
