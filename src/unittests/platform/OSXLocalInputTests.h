/*
 * Mono Sync -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Mono Sync Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include <QTest>

class OSXLocalInputTests : public QObject
{
  Q_OBJECT
private Q_SLOTS:
  void hardwareMouseIsLocal();
  void injectedMouseIsNotLocal();
  void keyboardIsIgnored();
};
