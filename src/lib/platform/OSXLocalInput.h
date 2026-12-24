/*
 * Mono Sync -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Mono Sync Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#pragma once

#include <ApplicationServices/ApplicationServices.h>

//! Check for use of a mouse or trackpad attached to this computer
/*!
Hardware events have no source process. Events posted by a process, including the
ones Mono Sync injects for the server, carry the process ID of the poster.
*/
inline bool isLocalMouseEvent(CGEventType type, CGEventRef event)
{
  switch (type) {
  case kCGEventMouseMoved:
  case kCGEventLeftMouseDown:
  case kCGEventLeftMouseDragged:
  case kCGEventRightMouseDown:
  case kCGEventRightMouseDragged:
  case kCGEventOtherMouseDown:
  case kCGEventOtherMouseDragged:
  case kCGEventScrollWheel:
    return CGEventGetIntegerValueField(event, kCGEventSourceUnixProcessID) == 0;
  default:
    return false;
  }
}
