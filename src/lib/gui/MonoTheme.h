/*
 * Mono Sync -- mouse and keyboard sharing utility
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#pragma once

#include <QApplication>
#include <QBoxLayout>
#include <QColor>
#include <QGroupBox>
#include <QLabel>
#include <QPalette>
#include <QPushButton>
#include <QRadioButton>
#include <QString>
#include <QStyle>
#include <QStyleFactory>

namespace deskflow::gui::theme {

/**
 * Flat, neutral colours with one blue accent. Light and dark follow the system.
 * Green, amber and red appear only to show state.
 */
struct Colors
{
  QColor window, card, field, raised, hover, line, ink, muted, disabled;
  QColor accent, accentHover, accentPress, onAccent, danger, success;
};

inline Colors darkColors()
{
  return {
      {0x1e, 0x1f, 0x24}, {0x26, 0x27, 0x2d}, {0x18, 0x19, 0x1d}, {0x2e, 0x2f, 0x36}, {0x37, 0x38, 0x40},
      {0x3a, 0x3b, 0x44}, {0xe6, 0xe7, 0xea}, {0x9b, 0x9d, 0xa6}, {0x65, 0x67, 0x70}, {0x4c, 0x8d, 0xff},
      {0x69, 0x9f, 0xff}, {0x3a, 0x78, 0xe6}, {0xff, 0xff, 0xff}, {0xf2, 0x68, 0x6b}, {0x3f, 0xb9, 0x50},
  };
}

inline Colors lightColors()
{
  return {
      {0xf3, 0xf4, 0xf6}, {0xff, 0xff, 0xff}, {0xff, 0xff, 0xff}, {0xff, 0xff, 0xff}, {0xee, 0xf0, 0xf3},
      {0xd5, 0xd8, 0xde}, {0x1c, 0x1e, 0x23}, {0x64, 0x69, 0x76}, {0xa0, 0xa4, 0xad}, {0x1f, 0x6f, 0xeb},
      {0x2f, 0x7b, 0xf3}, {0x1a, 0x5f, 0xd0}, {0xff, 0xff, 0xff}, {0xc6, 0x28, 0x28}, {0x1a, 0x7f, 0x37},
  };
}

/// True when the system palette is dark. Read this before the app sets its own palette.
inline bool systemIsDark()
{
  const QPalette p = QApplication::palette();
  return p.color(QPalette::WindowText).lightness() > p.color(QPalette::Window).lightness();
}

inline QPalette palette(const Colors &c)
{
  QPalette p;
  p.setColor(QPalette::Window, c.window);
  p.setColor(QPalette::WindowText, c.ink);
  p.setColor(QPalette::Base, c.card);
  p.setColor(QPalette::AlternateBase, c.raised);
  p.setColor(QPalette::ToolTipBase, c.raised);
  p.setColor(QPalette::ToolTipText, c.ink);
  p.setColor(QPalette::Text, c.ink);
  p.setColor(QPalette::PlaceholderText, c.muted);
  p.setColor(QPalette::Button, c.raised);
  p.setColor(QPalette::ButtonText, c.ink);
  p.setColor(QPalette::BrightText, c.accent);
  p.setColor(QPalette::Link, c.accent);
  p.setColor(QPalette::Highlight, c.accent);
  p.setColor(QPalette::HighlightedText, c.onAccent);
  p.setColor(QPalette::Mid, c.line);
  p.setColor(QPalette::Dark, c.line);
  p.setColor(QPalette::Disabled, QPalette::WindowText, c.disabled);
  p.setColor(QPalette::Disabled, QPalette::Text, c.disabled);
  p.setColor(QPalette::Disabled, QPalette::ButtonText, c.disabled);
  return p;
}

inline QString styleSheet(const Colors &c)
{
  // clang-format off
  QString s = QStringLiteral(R"(
QMainWindow, QDialog { background: @window@; }
QToolTip { background: @raised@; color: @ink@; border: 1px solid @line@; padding: 5px 8px; }

QGroupBox { border: 1px solid @line@; border-radius: 10px; margin-top: 10px; padding: 14px 12px 12px 12px; background: @card@; }
QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 6px; color: @muted@; }

QPushButton { background: @raised@; color: @ink@; border: 1px solid @line@; border-radius: 6px; padding: 3px 12px; }
QPushButton:hover { background: @hover@; }
QPushButton:pressed { background: @field@; }
QPushButton:disabled { color: @disabled@; background: @window@; }
QToolButton { background: transparent; color: @ink@; border: 1px solid transparent; border-radius: 6px; padding: 2px; }
QToolButton:hover { background: @hover@; }
QToolButton:disabled { color: @disabled@; }

QLineEdit, QSpinBox, QComboBox, QAbstractSpinBox, QKeySequenceEdit { background: @field@; color: @ink@; border: 1px solid @line@; border-radius: 6px; padding: 3px 8px; }
QLineEdit:focus, QSpinBox:focus, QComboBox:focus { border-color: @accent@; }
QLineEdit:read-only { color: @muted@; }
QComboBox QAbstractItemView { background: @card@; border: 1px solid @line@; selection-background-color: @accent@; selection-color: @onAccent@; outline: 0; }

QPlainTextEdit, QTextEdit, QListView, QTreeView, QTableView { background: @field@; border: 1px solid @line@; border-radius: 6px; }

QRadioButton, QCheckBox { spacing: 8px; }
QCheckBox::indicator { width: 16px; height: 16px; border-radius: 4px; border: 1px solid @muted@; background: @field@; }
QCheckBox::indicator:checked { background: @accent@; border-color: @accent@; }

QMenuBar { background: @window@; }
QMenuBar::item { padding: 5px 10px; border-radius: 5px; background: transparent; }
QMenuBar::item:selected { background: @hover@; }
QMenu { background: @card@; border: 1px solid @line@; padding: 4px; }
QMenu::item { padding: 6px 24px 6px 12px; border-radius: 4px; }
QMenu::item:selected { background: @accent@; color: @onAccent@; }
QMenu::separator { height: 1px; background: @line@; margin: 4px 8px; }

QStatusBar { background: @window@; border-top: 1px solid @line@; color: @muted@; }
QDockWidget { color: @muted@; }
QDockWidget::title { background: @window@; padding: 6px 10px; border-bottom: 1px solid @line@; }

QProgressBar { background: @hover@; border: none; border-radius: 3px; height: 6px; text-align: center; color: transparent; }
QProgressBar::chunk { border-radius: 3px; background: @accent@; }

QScrollBar:vertical { background: transparent; width: 10px; margin: 2px; }
QScrollBar::handle:vertical { background: @line@; border-radius: 3px; min-height: 28px; }
QScrollBar::handle:vertical:hover { background: @muted@; }
QScrollBar:horizontal { background: transparent; height: 10px; margin: 2px; }
QScrollBar::handle:horizontal { background: @line@; border-radius: 3px; min-width: 28px; }
QScrollBar::handle:horizontal:hover { background: @muted@; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; }
QScrollBar::add-page, QScrollBar::sub-page { background: transparent; }

QTabWidget::pane { border: 1px solid @line@; border-radius: 6px; }
QTabBar::tab { padding: 7px 14px; color: @muted@; border-bottom: 2px solid transparent; }
QTabBar::tab:selected { color: @ink@; border-bottom-color: @accent@; }
QHeaderView::section { background: @window@; color: @muted@; border: none; border-bottom: 1px solid @line@; padding: 5px; }

/* ---- Main window ---- */
QGroupBox#groupBox { margin-top: 0px; padding: 16px; border-radius: 10px; }
QGroupBox#groupBox::title { height: 0; padding: 0; margin: 0; }

QRadioButton#rbModeServer, QRadioButton#rbModeClient {
  border: 1px solid @line@; border-radius: 8px; padding: 12px 14px; background: @card@; color: @muted@; min-height: 40px; spacing: 10px; }
QRadioButton#rbModeServer:hover, QRadioButton#rbModeClient:hover { background: @hover@; color: @ink@; }
QRadioButton#rbModeServer:checked, QRadioButton#rbModeClient:checked { border: 1px solid @accent@; color: @ink@; background: @card@; }
QRadioButton#rbModeServer::indicator, QRadioButton#rbModeClient::indicator { width: 14px; height: 14px; border-radius: 8px; border: 1px solid @muted@; background: @field@; }
QRadioButton#rbModeServer::indicator:checked, QRadioButton#rbModeClient::indicator:checked { border: 5px solid @accent@; background: @onAccent@; width: 6px; height: 6px; }
QRadioButton#rbModeServer:disabled, QRadioButton#rbModeClient:disabled { color: @disabled@; }

QLabel#lblGuide { color: @muted@; padding: 2px 2px; }
QLabel#lblGuide[tone="todo"] { color: @ink@; }
QLabel#lblGuide[tone="ok"] { color: @ink@; }

QPushButton#btnToggleCore { background: @accent@; color: @onAccent@; border: 1px solid @accent@; border-radius: 8px; font-size: 14px; font-weight: 600; padding: 0px 24px; }
QPushButton#btnToggleCore:hover { background: @accentHover@; border-color: @accentHover@; }
QPushButton#btnToggleCore:pressed { background: @accentPress@; border-color: @accentPress@; }
QPushButton#btnToggleCore:disabled { background: @hover@; color: @disabled@; border-color: @line@; }
QPushButton#btnToggleCore[running="true"] { background: @raised@; color: @danger@; border: 1px solid @line@; }
QPushButton#btnToggleCore[running="true"]:hover { background: @hover@; }
QPushButton#btnRestartCore { border-radius: 8px; padding: 0px; }

QLabel#labelComputerName { color: @muted@; }
QLabel#lblComputerName { color: @ink@; font-weight: 600; }
QLabel#lblIpAddresses { color: @muted@; }
QLineEdit#lineHostname { min-height: 24px; }
)");
  // clang-format on
  const QPair<const char *, QColor> tokens[] = {
      {"@window@", c.window},   {"@card@", c.card},       {"@field@", c.field},   {"@raised@", c.raised},
      {"@hover@", c.hover},     {"@line@", c.line},       {"@ink@", c.ink},       {"@muted@", c.muted},
      {"@disabled@", c.disabled}, {"@accentHover@", c.accentHover}, {"@accentPress@", c.accentPress},
      {"@accent@", c.accent},   {"@onAccent@", c.onAccent}, {"@danger@", c.danger}, {"@success@", c.success},
  };
  for (const auto &[name, color] : tokens)
    s.replace(QLatin1String(name), color.name());
  return s;
}

/**
 * @brief Rearranges the main window controls into a clearer flow:
 * mode choice, a guide line, then one large Start button.
 * Works on object names, so it also works for a preview that loads MainWindow.ui.
 * @returns the guide label (owned by the group box), or nullptr when the layout is not found.
 */
inline QLabel *polishMainWindow(QWidget *root)
{
  auto *box = root->findChild<QGroupBox *>(QStringLiteral("groupBox"));
  auto *modeBar = root->findChild<QWidget *>(QStringLiteral("widgetModeSelection"));
  auto *buttons = root->findChild<QWidget *>(QStringLiteral("horizontalWidget"));
  auto *options = root->findChild<QWidget *>(QStringLiteral("widgetModeOptions"));
  auto *toggle = root->findChild<QPushButton *>(QStringLiteral("btnToggleCore"));
  auto *restart = root->findChild<QPushButton *>(QStringLiteral("btnRestartCore"));
  if (!box || !modeBar || !buttons || !options || !toggle || !restart)
    return nullptr;
  auto *vbox = qobject_cast<QBoxLayout *>(box->layout());
  auto *optionsRow = qobject_cast<QBoxLayout *>(options->layout());
  if (!vbox || !optionsRow)
    return nullptr;

  box->setTitle(QString());
  vbox->setSpacing(12);

  // Start / Stop moves out of the options row and gets its own full-width row.
  optionsRow->removeWidget(buttons);
  vbox->addWidget(buttons);
  if (auto *row = qobject_cast<QBoxLayout *>(buttons->layout())) {
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(8);
    row->setStretchFactor(toggle, 1);
  }
  // MainWindow.ui fixes these three at 32 px; the main button needs a little more room.
  constexpr int kButtonHeight = 40;
  buttons->setFixedHeight(kButtonHeight);
  toggle->setFixedHeight(kButtonHeight);
  restart->setFixedSize(kButtonHeight, kButtonHeight);
  restart->setIconSize(QSize(20, 20));
  toggle->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
  toggle->setCursor(Qt::PointingHandCursor);
  toggle->setIconSize(QSize(18, 18));
  restart->setCursor(Qt::PointingHandCursor);

  // Line the option rows up with the mode cards.
  optionsRow->setContentsMargins(0, 0, 0, 0);
  for (const auto *name : {"serverOptions", "clientOptions"}) {
    if (auto *w = root->findChild<QWidget *>(QLatin1String(name)); w && w->layout())
      w->layout()->setContentsMargins(0, 0, 0, 0);
  }

  for (const auto *name : {"rbModeServer", "rbModeClient"}) {
    if (auto *rb = root->findChild<QRadioButton *>(QLatin1String(name)))
      rb->setCursor(Qt::PointingHandCursor);
  }
  if (auto *layout = qobject_cast<QBoxLayout *>(modeBar->layout())) {
    layout->setSpacing(12);
    layout->setContentsMargins(0, 0, 0, 0);
  }

  auto *guide = new QLabel(box);
  guide->setObjectName(QStringLiteral("lblGuide"));
  guide->setWordWrap(true);
  guide->setTextFormat(Qt::PlainText);
  guide->setProperty("tone", QStringLiteral("wait"));
  vbox->insertWidget(vbox->indexOf(buttons), guide);
  return guide;
}

/// Sets the guide text and its tone ("todo", "wait" or "ok") and refreshes the style.
inline void setGuide(QLabel *guide, const QString &text, const char *tone)
{
  if (!guide)
    return;
  guide->setText(text);
  guide->setProperty("tone", QLatin1String(tone));
  guide->style()->unpolish(guide);
  guide->style()->polish(guide);
}

/// Marks the Start/Stop button as running (neutral Stop look) or not (blue Start look).
inline void setRunning(QPushButton *toggle, bool running)
{
  if (!toggle || toggle->property("running").toBool() == running)
    return;
  toggle->setProperty("running", running);
  toggle->style()->unpolish(toggle);
  toggle->style()->polish(toggle);
}

/**
 * @brief Applies the Mono Sync look to the whole application.
 * Call it before updateIconTheme(), so that the icons match light or dark.
 */
inline void apply(QApplication &app)
{
  const Colors colors = systemIsDark() ? darkColors() : lightColors();
  app.setStyle(QStyleFactory::create(QStringLiteral("fusion")));
  app.setPalette(palette(colors));
  app.setStyleSheet(styleSheet(colors));
}

} // namespace deskflow::gui::theme
