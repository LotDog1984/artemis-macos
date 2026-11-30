#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QAbstractListModel>
#include <QJsonObject>
#include <QTimer>
#include "nvcomputer.h"

class NvHTTP;

// Declare opaque pointers for Qt's meta-object system
// (Only declare if not already declared by clipboardmanager.h)
#ifndef NVCOMPUTER_OPAQUE_DECLARED
#define NVCOMPUTER_OPAQUE_DECLARED
Q_DECLARE_OPAQUE_POINTER(NvComputer*)
#endif

#ifndef NVHTTP_OPAQUE_DECLARED  
#define NVHTTP_OPAQUE_DECLARED
Q_DECLARE_OPAQUE_POINTER(NvHTTP*)
#endif

/**
 * @brief Runs the commands an Apollo host offers to this client
 *
 * The command list comes from the host's serverinfo response and requires the
 * server_cmd permission. A command is requested over the stream's control
 * channel, so it can only be sent while streaming.
 */
class ServerCommandManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool hasPermission READ hasPermission NOTIFY permissionChanged)
    QML_ELEMENT

public:
    explicit ServerCommandManager(QObject *parent = nullptr);

    bool hasPermission() const { return !m_commands.isEmpty(); }

    // Connection management
    void setConnection(NvComputer *computer);
    void clearConnection();

    Q_INVOKABLE void refreshCommands();
    Q_INVOKABLE void executeCommand(const QString &commandId);

    // Command list access
    Q_INVOKABLE QStringList getAvailableCommands() const;
    Q_INVOKABLE QString getCommandName(const QString &commandId) const;
    Q_INVOKABLE QString getCommandDescription(const QString &commandId) const;

signals:
    void permissionChanged();
    void commandsRefreshed();
    void commandExecuted(const QString& commandId, bool success, const QString& result);

private:
    NvComputer *m_computer;
    QStringList m_commands;
};
