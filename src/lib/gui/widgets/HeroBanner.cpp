/*
 * Mono Sync -- mouse and keyboard sharing utility
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "HeroBanner.h"

#include <QFont>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QRadialGradient>

#include <cmath>

namespace {
const QColor kLime{0xc6, 0xff, 0x3d};
const QColor kCyan{0x6a, 0xf0, 0xff};
const QColor kInk{0xf4, 0xf4, 0xf1};
const QColor kMute{0x8a, 0x8a, 0x93};

qreal ease(qreal k)
{
  return k < 0.5 ? 4 * k * k * k : 1 - std::pow(-2 * k + 2, 3) / 2;
}
} // namespace

HeroBanner::HeroBanner(QWidget *parent) : QWidget(parent)
{
  setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
  m_timer.setInterval(33);
  connect(&m_timer, &QTimer::timeout, this, qOverload<>(&QWidget::update));
  m_clock.start();
}

void HeroBanner::setState(deskflow::core::ConnectionState state)
{
  m_state = state;
  update();
}

QSize HeroBanner::sizeHint() const
{
  return {760, 132};
}

QSize HeroBanner::minimumSizeHint() const
{
  return {520, 132};
}

void HeroBanner::showEvent(QShowEvent *event)
{
  QWidget::showEvent(event);
  m_timer.start();
}

void HeroBanner::hideEvent(QHideEvent *event)
{
  QWidget::hideEvent(event);
  m_timer.stop();
}

void HeroBanner::paintEvent(QPaintEvent *)
{
  using deskflow::core::ConnectionState;
  const bool live = m_state == ConnectionState::Connected || m_state == ConnectionState::Listening;
  const bool busy = m_state == ConnectionState::Connecting;
  const qreal t = m_clock.elapsed() / 1000.0;
  const QColor accent = live ? kLime : (busy ? kCyan : kMute);

  QPainter p(this);
  p.setRenderHint(QPainter::Antialiasing);
  const QRectF r = rect();

  // Card background with soft glow that follows the state.
  QPainterPath card;
  card.addRoundedRect(r.adjusted(1, 1, -1, -1), 18, 18);
  QLinearGradient bg(r.topLeft(), r.bottomRight());
  bg.setColorAt(0, QColor(0x1a, 0x1b, 0x26));
  bg.setColorAt(1, QColor(0x07, 0x07, 0x0c));
  p.fillPath(card, bg);
  p.save();
  p.setClipPath(card);
  QRadialGradient glow(r.width() * 0.68, r.height() * 0.7, r.width() * 0.45);
  QColor g = accent;
  g.setAlpha(live ? 70 : (busy ? 45 : 18));
  glow.setColorAt(0, g);
  g.setAlpha(0);
  glow.setColorAt(1, g);
  p.fillRect(r, glow);
  // Faint grid.
  p.setPen(QPen(QColor(255, 255, 255, 10), 1));
  for (qreal x = 0; x < r.width(); x += 28)
    p.drawLine(QPointF(x, 0), QPointF(x, r.height()));
  for (qreal y = 0; y < r.height(); y += 28)
    p.drawLine(QPointF(0, y), QPointF(r.width(), y));
  p.restore();
  p.setPen(QPen(QColor(255, 255, 255, 30), 1));
  p.drawPath(card);

  // Brand mark.
  const qreal mx = 26, my = 30;
  p.setPen(QPen(kInk, 2.2));
  p.setBrush(Qt::NoBrush);
  p.drawRoundedRect(QRectF(mx, my, 30, 30), 8, 8);
  p.setPen(Qt::NoPen);
  const qreal pulse = live ? 0.65 + 0.35 * std::sin(t * 3) : 1.0;
  QColor dotc = accent;
  dotc.setAlphaF(pulse);
  p.setBrush(dotc);
  p.drawRoundedRect(QRectF(mx + 8, my + 8, 14, 14), 3, 3);

  // Wordmark and status line.
  QFont title = font();
  title.setPointSizeF(font().pointSizeF() * 1.9);
  title.setWeight(QFont::Black);
  title.setLetterSpacing(QFont::AbsoluteSpacing, 3);
  p.setFont(title);
  p.setPen(kInk);
  p.drawText(QPointF(mx + 44, my + 24), QStringLiteral("MONO SYNC"));

  QFont sub = font();
  sub.setPointSizeF(font().pointSizeF() * 0.95);
  sub.setLetterSpacing(QFont::AbsoluteSpacing, 1.6);
  p.setFont(sub);
  QString status;
  switch (m_state) {
  case ConnectionState::Connected:
    status = tr("LINKED");
    break;
  case ConnectionState::Listening:
    status = tr("READY - WAITING FOR A COMPUTER");
    break;
  case ConnectionState::Connecting:
    status = tr("CONNECTING...");
    break;
  default:
    status = tr("ONE CURSOR - TWO COMPUTERS");
    break;
  }
  p.setPen(accent);
  p.drawText(QPointF(mx, my + 62), status);

  // Two screens and the path between them.
  const qreal sw = qMin<qreal>(96, r.width() * 0.11), sh = sw * 0.62;
  const qreal cy = r.height() * 0.5;
  const QRectF a(r.width() * 0.46 - sw / 2, cy - sh / 2, sw, sh);
  const QRectF b(r.width() * 0.88 - sw / 2, cy - sh / 2, sw, sh);
  const QPointF pa(a.right() + 6, a.center().y());
  const QPointF pb(b.left() - 6, b.center().y());
  const QPointF c1(pa.x() + (pb.x() - pa.x()) * 0.3, cy - r.height() * 0.62);
  const QPointF c2(pa.x() + (pb.x() - pa.x()) * 0.7, cy - r.height() * 0.62);
  QPainterPath path(pa);
  path.cubicTo(c1, c2, pb);

  QPen arc(accent, live ? 2.2 : 1.4);
  if (!live)
    arc.setStyle(Qt::DashLine);
  QColor ac = accent;
  ac.setAlpha(live ? 200 : 110);
  arc.setColor(ac);
  p.setPen(arc);
  p.setBrush(Qt::NoBrush);
  p.drawPath(path);

  // Which screen is lit.
  qreal k = 0; // 0 = at A, 1 = at B
  if (live) {
    const qreal cycle = std::fmod(t, 4.0) / 4.0; // A->B, pause, B->A, pause
    if (cycle < 0.35)
      k = ease(cycle / 0.35);
    else if (cycle < 0.5)
      k = 1;
    else if (cycle < 0.85)
      k = 1 - ease((cycle - 0.5) / 0.35);
    else
      k = 0;
  } else if (busy) {
    k = 0.5 + 0.5 * std::sin(t * 4) * 0.35;
  }

  auto drawScreen = [&](const QRectF &s, qreal lit) {
    QColor edge = QColor(kInk);
    edge.setAlphaF(0.35 + 0.65 * lit);
    if (lit > 0.5 && live) {
      QRadialGradient halo(s.center(), sw);
      QColor hc = kLime;
      hc.setAlphaF(0.30 * lit);
      halo.setColorAt(0, hc);
      hc.setAlpha(0);
      halo.setColorAt(1, hc);
      p.setPen(Qt::NoPen);
      p.setBrush(halo);
      p.drawEllipse(s.center(), sw, sw);
    }
    p.setPen(QPen(edge, 2.4));
    p.setBrush(QColor(0x0b, 0x0b, 0x12));
    p.drawRoundedRect(s, 8, 8);
    p.setPen(QPen(QColor(255, 255, 255, 40), 2));
    p.drawLine(QPointF(s.left() + 10, s.center().y() - 4), QPointF(s.right() - 18, s.center().y() - 4));
    p.drawLine(QPointF(s.left() + 10, s.center().y() + 6), QPointF(s.center().x(), s.center().y() + 6));
    p.setPen(QPen(edge, 2.4, Qt::SolidLine, Qt::RoundCap));
    p.drawLine(QPointF(s.center().x() - 12, s.bottom() + 8), QPointF(s.center().x() + 12, s.bottom() + 8));
  };
  drawScreen(a, live ? 1 - k : 0.35);
  drawScreen(b, live ? k : 0.35);

  // Cursor travelling on the path.
  const QPointF cur = path.pointAtPercent(qBound<qreal>(0, k, 1));
  if (live || busy) {
    // Trail.
    for (int i = 1; i <= 10; ++i) {
      const qreal kk = qBound<qreal>(0, k - i * 0.018 * (k >= 0.999 || k <= 0.001 ? 0 : 1), 1);
      QColor tc = accent;
      tc.setAlphaF(0.22 * (1 - i / 11.0));
      p.setPen(Qt::NoPen);
      p.setBrush(tc);
      p.drawEllipse(path.pointAtPercent(kk), 6 - i * 0.4, 6 - i * 0.4);
    }
    const qreal ring = 9 + 4 * std::sin(t * 5);
    QColor rc = accent;
    rc.setAlphaF(0.35);
    p.setPen(QPen(rc, 1.2));
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(cur, ring, ring);
  }
  p.setPen(Qt::NoPen);
  p.setBrush(accent);
  p.drawEllipse(cur, 5, 5);
}
