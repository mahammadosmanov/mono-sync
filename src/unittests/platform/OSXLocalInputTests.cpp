/*
 * Mono Sync -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Mono Sync Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "OSXLocalInputTests.h"

#include "platform/OSXLocalInput.h"

#include <unistd.h>

namespace {
bool check(CGEventType type, int64_t sourcePid)
{
  CGEventRef event = CGEventCreate(nullptr);
  CGEventSetType(event, type);
  CGEventSetIntegerValueField(event, kCGEventSourceUnixProcessID, sourcePid);
  const bool result = isLocalMouseEvent(type, event);
  CFRelease(event);
  return result;
}
} // namespace

void OSXLocalInputTests::hardwareMouseIsLocal()
{
  QVERIFY(check(kCGEventMouseMoved, 0));
  QVERIFY(check(kCGEventLeftMouseDown, 0));
  QVERIFY(check(kCGEventLeftMouseDragged, 0));
  QVERIFY(check(kCGEventScrollWheel, 0));
}

void OSXLocalInputTests::injectedMouseIsNotLocal()
{
  QVERIFY(!check(kCGEventMouseMoved, getpid()));
  QVERIFY(!check(kCGEventLeftMouseDown, getpid()));
  QVERIFY(!check(kCGEventScrollWheel, getpid()));
}

void OSXLocalInputTests::keyboardIsIgnored()
{
  QVERIFY(!check(kCGEventKeyDown, 0));
}

QTEST_MAIN(OSXLocalInputTests)
