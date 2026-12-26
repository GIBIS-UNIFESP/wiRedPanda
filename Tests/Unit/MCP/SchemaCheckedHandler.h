// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QCoreApplication>
#include <QDir>
#include <QJsonObject>
#include <QTest>

#include "MCP/Server/Core/MCPValidator.h"

/**
 * \class SchemaCheckedHandler
 * \brief An MCP handler that fails the running test when it disagrees with schema-mcp.json.
 *
 * \details MCPProcessor replaces a response that its schema rejects with an error, and never
 * passes on a command that its schema rejects. Tests that call a handler directly skip both
 * checks, so a handler could pass its tests and still not work for any client.
 */
template<typename Handler>
class SchemaCheckedHandler : public Handler
{
public:
    using Handler::Handler;

    /// Set to false to test how the handler copes with values that only its schema rejects.
    bool checkCommands = true;

    QJsonObject handleCommand(const QString &command, const QJsonObject &params, const QJsonValue &requestId) override
    {
        const QJsonObject response = Handler::handleCommand(command, params, requestId);

        static MCPValidator validator(QDir(QCoreApplication::applicationDirPath()).absoluteFilePath("schema-mcp.json"));
        check(validator.validateResponse(response, command), "response", command);

        // Tests also send invalid commands on purpose, which the handler must reject itself
        if (checkCommands && response.contains("result")) {
            const QJsonObject request{{"jsonrpc", "2.0"}, {"method", command}, {"params", params}, {"id", requestId}};
            check(validator.validateCommand(request), "accepted command", command);
        }

        return response;
    }

private:
    static void check(const ValidationResult &result, const char *what, const QString &command)
    {
        if (!result.isValid) {
            const QString message = QStringLiteral("%1 of %2 does not match schema-mcp.json: %3")
                                        .arg(QLatin1String(what), command, result.errorMessage);
            QTest::qFail(qPrintable(message), __FILE__, __LINE__);
        }
    }
};
