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
#include <QPushButton>
#include <QRadioButton>
#include <QPalette>
#include <QString>
#include <QStyle>
#include <QStyleFactory>

namespace deskflow::gui::theme {

// Mono Sync palette: near-black surfaces, one lime accent, one cyan highlight.
inline const QColor kBase{0x06, 0x06, 0x0a};
inline const QColor kSurface{0x0e, 0x0e, 0x14};
inline const QColor kRaised{0x17, 0x17, 0x20};
inline const QColor kLine{0x2a, 0x2a, 0x36};
inline const QColor kInk{0xf4, 0xf4, 0xf1};
inline const QColor kMute{0x8a, 0x8a, 0x93};
inline const QColor kAccent{0xc6, 0xff, 0x3d};
inline const QColor kAccent2{0x6a, 0xf0, 0xff};

inline QPalette palette()
{
  QPalette p;
  p.setColor(QPalette::Window, kSurface);
  p.setColor(QPalette::WindowText, kInk);
  p.setColor(QPalette::Base, kBase);
  p.setColor(QPalette::AlternateBase, kRaised);
  p.setColor(QPalette::ToolTipBase, kRaised);
  p.setColor(QPalette::ToolTipText, kInk);
  p.setColor(QPalette::Text, kInk);
  p.setColor(QPalette::PlaceholderText, kMute);
  p.setColor(QPalette::Button, kRaised);
  p.setColor(QPalette::ButtonText, kInk);
  p.setColor(QPalette::BrightText, kAccent);
  p.setColor(QPalette::Link, kAccent2);
  p.setColor(QPalette::Highlight, kAccent);
  p.setColor(QPalette::HighlightedText, QColor(0x0a, 0x0d, 0x02));
  p.setColor(QPalette::Mid, kLine);
  p.setColor(QPalette::Dark, kBase);
  p.setColor(QPalette::Disabled, QPalette::WindowText, kMute);
  p.setColor(QPalette::Disabled, QPalette::Text, kMute);
  p.setColor(QPalette::Disabled, QPalette::ButtonText, kMute);
  return p;
}

inline QString styleSheet()
{
  // clang-format off
  return QStringLiteral(R"(
QWidget { selection-background-color: #c6ff3d; selection-color: #0a0d02; }
QMainWindow, QDialog { background: #0e0e14; }
QToolTip { background: #171720; color: #f4f4f1; border: 1px solid #2a2a36; padding: 6px 8px; }

QGroupBox { border: 1px solid #2a2a36; border-radius: 14px; margin-top: 14px; padding: 14px 10px 10px 10px; background: #0a0a10; }
QGroupBox::title { subcontrol-origin: margin; left: 16px; padding: 0 8px; color: #c6ff3d; letter-spacing: 1px; }

QPushButton, QToolButton { background: #171720; color: #f4f4f1; border: 1px solid #2a2a36; border-radius: 9px; padding: 3px 12px; }
QPushButton:hover, QToolButton:hover { border-color: #5a5a6c; background: #1e1e2a; }
QPushButton:pressed, QToolButton:pressed { background: #0e0e14; }
QPushButton:focus { border-color: #c6ff3d; }
QPushButton:disabled, QToolButton:disabled { color: #5c5c66; background: #101017; border-color: #1c1c25; }
QToolButton { padding: 2px; border-color: transparent; background: transparent; }
QToolButton:hover { border-color: #2a2a36; }

QLineEdit, QSpinBox, QComboBox, QAbstractSpinBox, QKeySequenceEdit { background: #06060a; color: #f4f4f1; border: 1px solid #2a2a36; border-radius: 9px; padding: 3px 8px; }
QLineEdit:focus, QSpinBox:focus, QComboBox:focus { border-color: #c6ff3d; }
QLineEdit:read-only { color: #8a8a93; }
QComboBox QAbstractItemView { background: #0e0e14; border: 1px solid #2a2a36; selection-background-color: #c6ff3d; selection-color: #0a0d02; outline: 0; }

QPlainTextEdit, QTextEdit, QListView, QTreeView, QTableView { background: #06060a; border: 1px solid #2a2a36; border-radius: 10px; }

QRadioButton, QCheckBox { spacing: 8px; }
QRadioButton::indicator { width: 14px; height: 14px; border-radius: 8px; border: 1px solid #5a5a6c; background: #06060a; }
QRadioButton::indicator:checked { border: 1px solid #c6ff3d; background: qradialgradient(cx:.5, cy:.5, radius:.5, fx:.5, fy:.5, stop:0 #c6ff3d, stop:.55 #c6ff3d, stop:.6 #06060a, stop:1 #06060a); }
QCheckBox::indicator { width: 14px; height: 14px; border-radius: 5px; border: 1px solid #5a5a6c; background: #06060a; }
QCheckBox::indicator:checked { background: #c6ff3d; border-color: #c6ff3d; }

QMenuBar { background: #0e0e14; }
QMenuBar::item { padding: 6px 12px; border-radius: 8px; background: transparent; }
QMenuBar::item:selected { background: #171720; }
QMenu { background: #0e0e14; border: 1px solid #2a2a36; border-radius: 10px; padding: 6px; }
QMenu::item { padding: 7px 26px 7px 14px; border-radius: 7px; }
QMenu::item:selected { background: #c6ff3d; color: #0a0d02; }
QMenu::separator { height: 1px; background: #2a2a36; margin: 6px 8px; }

QStatusBar { background: #06060a; border-top: 1px solid #2a2a36; color: #8a8a93; }
QDockWidget { color: #8a8a93; }
QDockWidget::title { background: #0a0a10; padding: 7px 10px; border-bottom: 1px solid #2a2a36; }

QProgressBar { background: #171720; border: none; border-radius: 5px; height: 8px; text-align: center; color: transparent; }
QProgressBar::chunk { border-radius: 5px; background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #6af0ff, stop:1 #c6ff3d); }

QScrollBar:vertical { background: transparent; width: 12px; margin: 2px; }
QScrollBar::handle:vertical { background: #2a2a36; border-radius: 4px; min-height: 28px; }
QScrollBar::handle:vertical:hover { background: #c6ff3d; }
QScrollBar:horizontal { background: transparent; height: 12px; margin: 2px; }
QScrollBar::handle:horizontal { background: #2a2a36; border-radius: 4px; min-width: 28px; }
QScrollBar::handle:horizontal:hover { background: #c6ff3d; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; }
QScrollBar::add-page, QScrollBar::sub-page { background: transparent; }

QTabWidget::pane { border: 1px solid #2a2a36; border-radius: 10px; }
QTabBar::tab { padding: 8px 16px; color: #8a8a93; border-bottom: 2px solid transparent; }
QTabBar::tab:selected { color: #f4f4f1; border-bottom-color: #c6ff3d; }
QHeaderView::section { background: #0e0e14; color: #8a8a93; border: none; border-bottom: 1px solid #2a2a36; padding: 6px; }

/* ---- Main window ---- */
QGroupBox#groupBox { border: 1px solid #2a2a36; border-radius: 18px; margin-top: 4px; padding: 18px; background: #0a0a10; }
QGroupBox#groupBox::title { height: 0; padding: 0; margin: 0; }

QRadioButton#rbModeServer, QRadioButton#rbModeClient {
  border: 1px solid #2a2a36; border-radius: 16px; padding: 14px 18px; background: #0e0e14;
  color: #8a8a93; min-height: 52px; font-size: 13px; spacing: 0px; }
QRadioButton#rbModeServer::indicator, QRadioButton#rbModeClient::indicator { width: 0px; height: 0px; border: none; background: transparent; }
QRadioButton#rbModeServer:hover, QRadioButton#rbModeClient:hover { border-color: #5a5a6c; color: #f4f4f1; background: #13131b; }
QRadioButton#rbModeServer:checked, QRadioButton#rbModeClient:checked {
  border: 2px solid #c6ff3d; color: #f4f4f1; padding: 13px 17px;
  background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #1a2208, stop:1 #0e0e14); }
QRadioButton#rbModeServer:disabled, QRadioButton#rbModeClient:disabled { color: #4a4a54; border-color: #1c1c25; }

QLabel#lblGuide { background: #10131a; border: 1px solid #23303a; border-left: 3px solid #6af0ff; border-radius: 10px; padding: 10px 14px; color: #dfe6ea; }
QLabel#lblGuide[tone="ok"] { border-left-color: #c6ff3d; background: #12160c; border-color: #2c3a16; }
QLabel#lblGuide[tone="wait"] { border-left-color: #6af0ff; }
QLabel#lblGuide[tone="todo"] { border-left-color: #febc2e; background: #17140a; border-color: #3a3216; }

QPushButton#btnToggleCore { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #d8ff6a, stop:1 #b4ee22); color: #0a0d02;
  border: 1px solid #d6ff5c; border-radius: 16px; font-size: 16px; font-weight: 800; min-height: 0px; padding: 0px 28px; }
QPushButton#btnToggleCore:hover { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #e6ff94, stop:1 #c6ff3d); }
QPushButton#btnToggleCore:pressed { background: #a4dc18; }
QPushButton#btnToggleCore:disabled { background: #14160d; color: #4d5535; border: 1px dashed #2a3318; }
QPushButton#btnToggleCore[running="true"] { background: #1b0f12; color: #ff7a8a; border: 1px solid #ff5f6d; }
QPushButton#btnToggleCore[running="true"]:hover { background: #2a1217; }
QPushButton#btnRestartCore { border-radius: 16px; padding: 0px; }

QLabel#lblComputerName { color: #c6ff3d; font-weight: 700; background: rgba(198,255,61,.08); border: 1px solid rgba(198,255,61,.3); border-radius: 12px; padding: 3px 12px; }
QLabel#labelComputerName { color: #8a8a93; }
QLabel#lblIpAddresses { color: #6af0ff; }
QPushButton#btnConfigureServer, QPushButton#btnConfigureClient { border-radius: 10px; }
QLineEdit#lineHostname { min-height: 26px; font-size: 14px; border-radius: 12px; padding-left: 12px; }
)");
  // clang-format on
}


/**
 * @brief Rearranges the main window controls into a clearer flow:
 * mode cards, then a guide line, then one large Start button.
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
  vbox->setSpacing(14);

  // Start / Stop moves out of the options row and gets its own full-width row.
  optionsRow->removeWidget(buttons);
  vbox->addWidget(buttons);
  if (auto *row = qobject_cast<QBoxLayout *>(buttons->layout())) {
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(10);
    row->setStretchFactor(toggle, 1);
  }
  // MainWindow.ui fixes these three at 32 px; the large buttons need more room.
  constexpr int kBigButton = 52;
  buttons->setFixedHeight(kBigButton);
  toggle->setFixedHeight(kBigButton);
  restart->setFixedSize(kBigButton, kBigButton);
  restart->setIconSize(QSize(22, 22));
  toggle->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
  toggle->setCursor(Qt::PointingHandCursor);
  toggle->setIconSize(QSize(22, 22));
  restart->setCursor(Qt::PointingHandCursor);

  for (const auto *name : {"rbModeServer", "rbModeClient"}) {
    if (auto *rb = root->findChild<QRadioButton *>(QLatin1String(name)))
      rb->setCursor(Qt::PointingHandCursor);
  }
  if (auto *layout = qobject_cast<QBoxLayout *>(modeBar->layout())) {
    layout->setSpacing(14);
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

/// Sets the guide text and its colour tone ("todo", "wait" or "ok") and refreshes the style.
inline void setGuide(QLabel *guide, const QString &text, const char *tone)
{
  if (!guide)
    return;
  guide->setText(text);
  guide->setProperty("tone", QLatin1String(tone));
  guide->style()->unpolish(guide);
  guide->style()->polish(guide);
}

/// Marks the Start/Stop button as running (red Stop look) or not (lime Start look).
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
 * Call it before updateIconTheme(), so that icons use the dark set.
 */
inline void apply(QApplication &app)
{
  app.setStyle(QStyleFactory::create(QStringLiteral("fusion")));
  app.setPalette(palette());
  app.setStyleSheet(styleSheet());
}

} // namespace deskflow::gui::theme
