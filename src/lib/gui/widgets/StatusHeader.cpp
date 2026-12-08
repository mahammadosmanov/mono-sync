/*
 * Mono Sync -- mouse and keyboard sharing utility
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "StatusHeader.h"

#include <QFont>
#include <QPainter>
#include <QPalette>

namespace {
constexpr int kHeight = 84;
constexpr qreal kRadius = 10;

QColor stateColor(deskflow::core::ConnectionState state, bool dark)
{
  using deskflow::core::ConnectionState;
  switch (state) {
  case ConnectionState::Connected:
    return dark ? QColor(0x3f, 0xb9, 0x50) : QColor(0x1a, 0x7f, 0x37);
  case ConnectionState::Connecting:
  case ConnectionState::Listening:
    return dark ? QColor(0xd2, 0x99, 0x22) : QColor(0x9a, 0x67, 0x00);
  default:
    return {};
  }
}

// One simple computer symbol: screen outline and a short stand.
void drawComputer(QPainter &p, const QRectF &r, const QColor &color)
{
  p.setPen(QPen(color, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
  p.setBrush(Qt::NoBrush);
  const QRectF screen(r.left(), r.top(), r.width(), r.height() * 0.78);
  p.drawRoundedRect(screen, 3, 3);
  const qreal cx = r.center().x();
  p.drawLine(QPointF(cx, screen.bottom()), QPointF(cx, r.bottom() - 1));
  p.drawLine(QPointF(cx - r.width() * 0.2, r.bottom() - 1), QPointF(cx + r.width() * 0.2, r.bottom() - 1));
}
} // namespace

StatusHeader::StatusHeader(QWidget *parent) : QWidget(parent)
{
  setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
  setFixedHeight(kHeight);
}

void StatusHeader::setState(deskflow::core::ConnectionState state)
{
  m_state = state;
  update();
}

QSize StatusHeader::sizeHint() const
{
  return {640, kHeight};
}

QSize StatusHeader::minimumSizeHint() const
{
  return {420, kHeight};
}

void StatusHeader::paintEvent(QPaintEvent *)
{
  using deskflow::core::ConnectionState;
  const QPalette pal = palette();
  const bool dark = pal.color(QPalette::WindowText).lightness() > pal.color(QPalette::Window).lightness();
  const QColor ink = pal.color(QPalette::WindowText);
  const QColor muted = pal.color(QPalette::PlaceholderText);
  const QColor border = pal.color(QPalette::Mid);
  const QColor stateC = stateColor(m_state, dark);
  const bool active = stateC.isValid();

  QString title;
  QString detail;
  switch (m_state) {
  case ConnectionState::Connected:
    title = tr("Connected");
    detail = tr("Keyboard and mouse are shared.");
    break;
  case ConnectionState::Listening:
    title = tr("Ready");
    detail = tr("Waiting for another computer.");
    break;
  case ConnectionState::Connecting:
    title = tr("Connecting");
    detail = tr("Looking for the other computer.");
    break;
  default:
    title = tr("Not connected");
    detail = tr("Keyboard and mouse are not shared.");
    break;
  }

  QPainter p(this);
  p.setRenderHint(QPainter::Antialiasing);

  // Card.
  const QRectF card = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
  p.setPen(QPen(border, 1));
  p.setBrush(pal.color(QPalette::Base));
  p.drawRoundedRect(card, kRadius, kRadius);

  // Computer symbols with a link line.
  const qreal pad = 22;
  const QSizeF cs(34, 30);
  const qreal cy = card.center().y() - 2;
  const QRectF left(card.left() + pad, cy - cs.height() / 2, cs.width(), cs.height());
  const QRectF right(left.right() + 54, left.top(), cs.width(), cs.height());
  const QColor symbol = active ? ink : muted;
  drawComputer(p, left, symbol);
  drawComputer(p, right, symbol);
  QPen link(active ? stateC : border, active ? 2.0 : 1.4);
  if (!active)
    link.setStyle(Qt::DashLine);
  p.setPen(link);
  const qreal ly = left.top() + cs.height() * 0.39;
  p.drawLine(QPointF(left.right() + 6, ly), QPointF(right.left() - 6, ly));

  // Text block.
  const qreal tx = right.right() + 26;
  QFont tf = font();
  tf.setPointSizeF(font().pointSizeF() * 1.35);
  tf.setWeight(QFont::DemiBold);
  const QFontMetricsF tm(tf);
  const QFontMetricsF fm(font());
  const qreal blockH = tm.height() + 4 + fm.height();
  const qreal top = card.center().y() - blockH / 2;

  // State dot before the title.
  const qreal dot = 8;
  if (active) {
    p.setPen(Qt::NoPen);
    p.setBrush(stateC);
    p.drawEllipse(QPointF(tx + dot / 2, top + tm.height() / 2), dot / 2, dot / 2);
  }
  p.setFont(tf);
  p.setPen(ink);
  p.drawText(QPointF(active ? tx + dot + 8 : tx, top + tm.ascent()), title);

  p.setFont(font());
  p.setPen(muted);
  const QString elided = fm.elidedText(detail, Qt::ElideRight, card.right() - tx - pad);
  p.drawText(QPointF(tx, top + tm.height() + 4 + fm.ascent()), elided);
}
