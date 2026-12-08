/*
 * Mono Sync -- mouse and keyboard sharing utility
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#pragma once

#include "common/Enums.h"

#include <QWidget>

/**
 * @brief Calm status header: two computer symbols joined by a line, a state title, and one detail line.
 * It has no animation. Colours come from the application palette.
 */
class StatusHeader : public QWidget
{
  Q_OBJECT
public:
  explicit StatusHeader(QWidget *parent = nullptr);
  void setState(monosync::core::ConnectionState state);
  QSize sizeHint() const override;
  QSize minimumSizeHint() const override;

protected:
  void paintEvent(QPaintEvent *event) override;

private:
  monosync::core::ConnectionState m_state = monosync::core::ConnectionState::Disconnected;
};
