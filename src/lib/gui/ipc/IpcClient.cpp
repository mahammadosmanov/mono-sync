/*
 * Mono Sync -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2025-2026 Synergy App Ltd
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "IpcClient.h"

#include "common/VersionInfo.h"

#include <QDebug>
#include <QLocalSocket>
#include <QTimer>

namespace monosync::gui::ipc {

namespace {

bool isSensitiveMessage(const QString &message)
{
  return message.startsWith(QStringLiteral("fileTransfer="));
}

} // namespace

IpcClient::IpcClient(QObject *parent, const QString &socketName, const QString &typeName)
    : QObject(parent),
      m_socket{new QLocalSocket(this)},
      m_socketName(socketName), // NOSONAR - Qt memory
      m_typeName(typeName)
{
  connect(m_socket, &QLocalSocket::disconnected, this, &IpcClient::handleDisconnected);
  connect(m_socket, &QLocalSocket::errorOccurred, this, &IpcClient::handleErrorOccurred);
  connect(m_socket, &QLocalSocket::readyRead, this, &IpcClient::handleReadyRead);
}

void IpcClient::connectToServer()
{
  if (m_state == State::Connecting) {
    qWarning().noquote() << QStringLiteral("%1 ipc client already connecting to server").arg(m_typeName);
    return;
  }

  if (m_state != State::Unconnected) {
    qDebug().noquote() << QStringLiteral("%1 ipc client not in unconnected state, disconnecting").arg(m_typeName);
    disconnectFromServer();
  }

  if (m_socket->state() != QLocalSocket::UnconnectedState) {
    qWarning().noquote(
    ) << QStringLiteral("%1 ipc client socket not in unconnected state, disconnecting").arg(m_typeName);
    disconnectFromServer();
  }

  m_retryCount = 0;
  m_serverPeerVerified = false;
  m_readBuffer.clear();
  attemptConnection();
}

void IpcClient::attemptConnection()
{
  if (const int retryLimit = 3; m_retryCount >= retryLimit) {
    qWarning().noquote() << QStringLiteral("%1 ipc client failed to connect after %2 attempts")
                                .arg(m_typeName, QString::number(retryLimit));
    m_state = State::Unconnected;
    Q_EMIT connectionFailed();
    return;
  }

  if (m_retryCount == 0) {
    qDebug().noquote() << QStringLiteral("%1 ipc client connecting to server: %2").arg(m_typeName, m_socketName);
  } else {
    qDebug().noquote() << QStringLiteral("%1 ipc client retrying connection, attempt: %2")
                              .arg(m_typeName, QString::number(m_retryCount + 1));
  }

  m_state = State::Connecting;
  m_retryCount++;

  connect(
      m_socket, &QLocalSocket::connected, this,
      [this] {
        const auto versionId = QStringLiteral("%1+%2").arg(kVersion, kVersionGitSha);
        m_socket->write(QStringLiteral("hello=%1\n").arg(versionId).toUtf8());
        qDebug().noquote() << QStringLiteral("%1 ipc client sent hello with version: %2").arg(m_typeName, versionId);
      },
      Qt::SingleShotConnection
  );

  connect(
      m_socket, &QLocalSocket::errorOccurred, this,
      [this] {
        qWarning().noquote(
        ) << QStringLiteral("%1 ipc client failed to connect: %2").arg(m_typeName, m_socket->errorString());
        m_socket->disconnectFromServer();
        m_state = State::Unconnected;
        QTimer::singleShot(0, this, &IpcClient::attemptConnection);
      },
      Qt::SingleShotConnection
  );

  m_socket->connectToServer(m_socketName);
}

void IpcClient::disconnectFromServer()
{
  m_state = State::Disconnecting;
  qDebug().noquote() << QStringLiteral("%1 ipc client disconnecting from server").arg(m_typeName);
  m_socket->disconnectFromServer();
  m_state = State::Unconnected;
  m_readBuffer.clear();
}

void IpcClient::handleDisconnected()
{
  if (m_state == State::Connecting) {
    return;
  }

  qDebug().noquote() << QStringLiteral("%1 ipc client disconnected from server").arg(m_typeName);
  const auto wasConnected = m_state == State::Connected;
  m_state = State::Unconnected;

  if (wasConnected) {
    Q_EMIT connectionFailed();
  }
}

void IpcClient::handleErrorOccurred()
{
  if (m_state == State::Connecting) {
    return;
  }

  qWarning().noquote() << QStringLiteral("%1 ipc client error: %2").arg(m_typeName, m_socket->errorString());

  if (m_state == State::Connected) {
    disconnectFromServer();
    Q_EMIT connectionFailed();
  }
}

void IpcClient::handleReadyRead()
{
  constexpr qint64 kReadBlockSize = 16 * 1024;
  constexpr qsizetype kMaximumLineSize = 64 * 1024;
  while (m_socket->bytesAvailable() > 0) {
    const auto block = m_socket->read(kReadBlockSize);
    if (block.isEmpty()) {
      break;
    }
    m_readBuffer.append(block);
    while (true) {
      const auto index = m_readBuffer.indexOf('\n');
      if (index < 0) {
        break;
      }
      if (index > kMaximumLineSize) {
        qWarning().noquote() << QStringLiteral("%1 ipc client received an oversized message").arg(m_typeName);
        m_readBuffer.clear();
        disconnectFromServer();
        Q_EMIT connectionFailed();
        return;
      }
      const auto message = QString::fromUtf8(m_readBuffer.left(index));
      m_readBuffer.remove(0, index + 1);

      if (isSensitiveMessage(message)) {
        qDebug().noquote() << QStringLiteral("%1 ipc client received file-transfer command").arg(m_typeName);
      } else {
        qDebug().noquote() << QStringLiteral("%1 ipc client message: %2").arg(m_typeName, message);
      }
      const auto parts = message.split('=');
      if (parts.isEmpty()) {
        qWarning().noquote() << QStringLiteral("%1 ipc client got invalid message").arg(m_typeName);
        continue;
      }

      if (m_state == State::Connecting) {
        handleHandshakeMessage(parts);
        continue;
      }

      if (parts.at(0) == QStringLiteral("bye")) {
        qDebug().noquote() << QStringLiteral("%1 ipc server is shutting down").arg(m_typeName);
        disconnectFromServer();
        Q_EMIT serverShutdown();
        return;
      }

      processCommand(parts.at(0), parts);
    }
    if (m_readBuffer.size() > kMaximumLineSize) {
      qWarning().noquote() << QStringLiteral("%1 ipc client received an oversized message").arg(m_typeName);
      m_readBuffer.clear();
      disconnectFromServer();
      Q_EMIT connectionFailed();
      return;
    }
  }
}

void IpcClient::handleHandshakeMessage(const QStringList &parts)
{
  m_serverPeerVerified = verifyServerPeer();
  if (parts.at(0) == QStringLiteral("error")) {
    const auto detail = parts.size() >= 2 ? parts.at(1) : QStringLiteral("unknown");
    qCritical().noquote() << QStringLiteral("%1 ipc server rejected connection: %2").arg(m_typeName, detail);
    disconnectFromServer();
    Q_EMIT connectionFailed();
    return;
  }

  const auto versionId = QStringLiteral("%1+%2").arg(kVersion, kVersionGitSha);

  if (parts.at(0) == QStringLiteral("versionMismatch")) {
    const auto serverVersion = parts.size() >= 2 ? parts.at(1) : QStringLiteral("unknown");
    qWarning().noquote(
    ) << QStringLiteral("%1 ipc version mismatch (client: %2, server: %3)").arg(m_typeName, versionId, serverVersion);
    m_state = State::Connected;
    Q_EMIT versionMismatch();
    return;
  }

  if (parts.at(0) != QStringLiteral("hello")) {
    return;
  }

  if (parts.size() < 2) {
    qCritical().noquote() << QStringLiteral("%1 ipc server hello missing version").arg(m_typeName);
    disconnectFromServer();
    Q_EMIT connectionFailed();
    return;
  }

  m_state = State::Connected;
  qDebug().noquote() << QStringLiteral("%1 ipc client connected").arg(m_typeName);
  Q_EMIT connected();
}

void IpcClient::sendMessage(const QString &message)
{
  if (m_state != State::Connected) {
    qWarning().noquote() << QStringLiteral("%1 cannot send command, ipc client not connected").arg(m_typeName);
    return;
  }

  m_socket->write(message.toUtf8() + "\n");
  if (isSensitiveMessage(message)) {
    qDebug().noquote() << QStringLiteral("%1 ipc client sent file-transfer command").arg(m_typeName);
  } else {
    qDebug().noquote() << QStringLiteral("%1 ipc client sent message: %2").arg(m_typeName, message);
  }
}

} // namespace monosync::gui::ipc
