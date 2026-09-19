/*
 * InputLockWidget.cpp - Hinweisfenster, das Maus und Tastatur sperrt, ohne den Bildschirm zu verdecken
 *
 * Veyon-Add-on "Eingaben sperren" (InputLock)
 * Copyright (c) 2026 Julian Rahn [mcjura03]
 *
 * Based on ScreenLockFeaturePlugin / LockWidget from Veyon - https://veyon.io
 * Copyright (c) 2017-2026 Tobias Junghans <tobydox@veyon.io>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

// Anders als der LockWidget der Veyon-Bildschirmsperre wird hier KEIN Vollbildfenster
// (und kein Screenshot) über den Desktop gelegt. Gesperrt wird über:
//   - PlatformInputDeviceFunctions::disableInputDevices()
//       Windows:       Interception-Treiber + Deaktivieren der HID-Geräte (Tastatur und Maus)
//       Linux/X11:     leere Tastaturbelegung (Tastatur)
//       Linux/Wayland: Veyon-Input-Block-Helper
//   - X11-Pointer-/Keyboard-Grab auf dieses Fenster (Maus unter Linux/X11)

#include <QCloseEvent>
#include <QGuiApplication>
#include <QPainter>
#include <QScreen>

#include "InputLockWidget.h"
#include "PlatformCoreFunctions.h"
#include "PlatformInputDeviceFunctions.h"
#include "VeyonCore.h"


InputLockWidget::InputLockWidget(QWidget* parent) :
	QWidget(parent, Qt::X11BypassWindowManagerHint | Qt::FramelessWindowHint |
					Qt::WindowStaysOnTopHint | Qt::Tool),
	m_text(tr("Maus und Tastatur sind gesperrt"))
{
	setWindowTitle({});
	setAttribute(Qt::WA_DeleteOnClose, false);

	// ohne Bildschirm (z. B. Sitzung ohne Anzeige) kein Nullzeiger-Zugriff
	const auto* primaryScreen = QGuiApplication::primaryScreen();
	const auto screenGeometry = primaryScreen ? primaryScreen->geometry() : QRect(0, 0, 1024, 768);

#ifdef INPUTLOCK_SHOW_INDICATOR
	// kleiner Hinweis oben mittig auf dem Hauptbildschirm
	QFont f = font();
	f.setPointSizeF(f.pointSizeF() * 1.2);
	f.setBold(true);
	setFont(f);

	const auto textSize = fontMetrics().size(Qt::TextSingleLine, m_text);
	const QSize badgeSize(textSize.width() + 40, textSize.height() + 16);
	setFixedSize(badgeSize);
	move(screenGeometry.x() + (screenGeometry.width() - badgeSize.width()) / 2, screenGeometry.y() + 8);
#else
	// praktisch unsichtbares Mini-Fenster – wird nur für die Maus-/Tastatur-Grabs benötigt
	setFixedSize(1, 1);
	move(screenGeometry.topLeft());
	setWindowOpacity(0.01);
#endif

	// Anders als die Bildschirmsperre wird setSystemUiState(false) bewusst NICHT aufgerufen:
	// Desktop, Taskleiste und Startmenü bleiben sichtbar (die Veyon-Optionen
	// "Taskleiste/Startmenü/Desktop bei Bildschirmsperre ausblenden" gelten hier nicht).
	VeyonCore::platform().inputDeviceFunctions().disableInputDevices();

	show();
	VeyonCore::platform().coreFunctions().raiseWindow(this, true);

	// Mauszeiger ausblenden: bei einem aktiven Grab zeigt X11 überall den Cursor dieses Fensters an
	setCursor(Qt::BlankCursor);
	QGuiApplication::setOverrideCursor(Qt::BlankCursor);

	setFocusPolicy(Qt::StrongFocus);
	setFocus();
	grabMouse();
	grabKeyboard();

	// regelmäßig nach vorne holen und Grabs erneuern, falls ein anderes Fenster sie übernommen hat
	connect(&m_raiseTimer, &QTimer::timeout, this, &InputLockWidget::keepOnTop);
	m_raiseTimer.start(1000);
}



InputLockWidget::~InputLockWidget()
{
	m_raiseTimer.stop();

	releaseKeyboard();
	releaseMouse();

	VeyonCore::platform().inputDeviceFunctions().enableInputDevices();

	QGuiApplication::restoreOverrideCursor();
}



void InputLockWidget::paintEvent(QPaintEvent* event)
{
	Q_UNUSED(event)

#ifdef INPUTLOCK_SHOW_INDICATOR
	QPainter p(this);
	p.setRenderHint(QPainter::Antialiasing);
	p.fillRect(rect(), QColor(40, 40, 40));
	p.setPen(QColor(230, 80, 60));
	p.drawRect(rect().adjusted(0, 0, -1, -1));
	p.setPen(Qt::white);
	p.drawText(rect(), Qt::AlignCenter, m_text);
#endif
}



void InputLockWidget::closeEvent(QCloseEvent* event)
{
	// nur der Veyon-Worker darf das Fenster schließen (über delete)
	event->ignore();
}



void InputLockWidget::keepOnTop()
{
	VeyonCore::platform().coreFunctions().raiseWindow(this, true);
	grabMouse();
	grabKeyboard();
}
