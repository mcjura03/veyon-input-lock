/*
 * InputLockWidget.h - Deklaration des Sperr-Hinweisfensters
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

#pragma once

#include <QTimer>
#include <QWidget>

class InputLockWidget : public QWidget
{
	Q_OBJECT
public:
	explicit InputLockWidget(QWidget* parent = nullptr);
	~InputLockWidget() override;

protected:
	void paintEvent(QPaintEvent* event) override;
	void closeEvent(QCloseEvent* event) override;

private:
	void keepOnTop();

	QString m_text;
	QTimer m_raiseTimer;

};
