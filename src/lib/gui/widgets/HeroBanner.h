/*
 * Mono Sync -- mouse and keyboard sharing utility
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#pragma once

#include "common/Enums.h"

#include <QElapsedTimer>
#include <QTimer>
#include <QWidget>

/**
 * @brief Painted header: brand mark, two screens and a cursor that travels between them.
 * The animation shows the connection state and only runs while the widget is visible.
 */
class HeroBanner : public QWidget
{
  Q_OBJECT
public:
  explicit HeroBanner(QWidget *parent = nullptr);
  void setState(deskflow::core::ConnectionState state);
  QSize sizeHint() const override;
  QSize minimumSizeHint() const override;

protected:
  void paintEvent(QPaintEvent *event) override;
  void showEvent(QShowEvent *event) override;
  void hideEvent(QHideEvent *event) override;

private:
  deskflow::core::ConnectionState m_state = deskflow::core::ConnectionState::Disconnected;
  QElapsedTimer m_clock;
  QTimer m_timer;
};
