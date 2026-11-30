#include "servercommandmanager.h"
#include "nvcomputer.h"
#include "streaming/session.h"
#include <QDebug>
#include <Limelight.h>

ServerCommandManager::ServerCommandManager(QObject *parent)
    : QObject(parent)
    , m_computer(nullptr)
{
}

void ServerCommandManager::setConnection(NvComputer *computer)
{
    m_computer = computer;
    refreshCommands();
}

void ServerCommandManager::clearConnection()
{
    setConnection(nullptr);
}

void ServerCommandManager::refreshCommands()
{
    QStringList commands;
    if (m_computer) {
        // Apollo only lists commands in serverinfo when this client has the
        // permission to run them, so an empty list means there is nothing to do.
        QReadLocker lock(&m_computer->lock);
        commands = m_computer->serverCommands;
    }

    bool hadPermission = hasPermission();
    m_commands = commands;

    emit commandsRefreshed();
    if (hadPermission != hasPermission()) {
        emit permissionChanged();
    }
}

void ServerCommandManager::executeCommand(const QString &commandId)
{
    // The host identifies a command by its position in the serverinfo list
    int index = m_commands.indexOf(commandId);
    if (index < 0) {
        emit commandExecuted(commandId, false, tr("The host doesn't offer this command"));
        return;
    }

    if (!Session::get()) {
        emit commandExecuted(commandId, false, tr("Commands can only be sent while streaming"));
        return;
    }

    // Non-zero means the request was queued. The host sends no result back.
    bool sent = LiSendExecServerCmd(static_cast<uint8_t>(index)) != 0;
    qInfo() << "Server command" << commandId << (sent ? "sent" : "could not be sent");
    emit commandExecuted(commandId, sent,
                         sent ? tr("Command sent to host") : tr("Could not send the command"));
}

QStringList ServerCommandManager::getAvailableCommands() const
{
    return m_commands;
}

QString ServerCommandManager::getCommandName(const QString &commandId) const
{
    return commandId;
}

QString ServerCommandManager::getCommandDescription(const QString &commandId) const
{
    return tr("Run \"%1\" on the host").arg(commandId);
}
