/*
 * Mono Sync -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2025-2026 Synergy App Ltd
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#pragma once

#include "IpcServer.h"

#include <QObject>
#include <QSet>

class QLocalSocket;
class IEventQueue;

namespace monosync::core::ipc {

class CoreIpcServer : public IpcServer
{
  Q_OBJECT

public:
  explicit CoreIpcServer(QObject *parent, IEventQueue *events);
  CoreIpcServer(QObject *parent, IEventQueue *events, const QString &serverName);

  static CoreIpcServer &instance();

private:
  void processCommand(QLocalSocket *clientSocket, const QString &command, const QStringList &parts) override;

  IEventQueue *m_events = nullptr;
};

} // namespace monosync::core::ipc
