/*
 * KeepAnEyeOnItLicenseKeys.h - öffentliche Schlüssel des Lizenzgebers
 *
 * Copyright (c) 2026 Julian Rahn [mcjura03]
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Identische Kopie in allen drei Add-ons, siehe KeepAnEyeOnItLicense.h.
 *
 * Schlüssel-ID -> öffentlicher RSA-Schlüssel (mindestens 3072 Bit, PEM "BEGIN PUBLIC KEY").
 * Nur öffentliche Schlüssel gehören hierher; der private Schlüssel bleibt beim Lizenzgeber
 * (YubiKey oder Offline-Rechner) und kommt nie in ein Repository oder eine CI.
 *
 * Solange die Liste leer ist, ist die Lizenzprüfung aus (keine Begrenzung). Mit dem ersten
 * Schlüssel gilt: ohne gültige Lizenz FreeSeats Geräte, sonst die lizenzierte Platzzahl.
 * Für einen Schlüsselwechsel den neuen Schlüssel unter neuer ID ergänzen und den alten erst
 * entfernen, wenn alle damit signierten Lizenzen abgelaufen sind.
 */

#pragma once

#include <QByteArray>
#include <QMap>
#include <QString>

namespace KeepAnEyeOnItLicense {

inline QMap<QString, QByteArray> publicKeys()
{
	return {
		// { QStringLiteral("k1"), QByteArrayLiteral("-----BEGIN PUBLIC KEY-----\n" "…" "\n-----END PUBLIC KEY-----\n") },
	};
}

}
