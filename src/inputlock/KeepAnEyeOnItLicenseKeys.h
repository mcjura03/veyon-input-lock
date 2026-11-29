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
 * Solange die Liste leer ist, ist die Lizenzprüfung aus (keine Begrenzung). Mit einem Schlüssel
 * gilt: ohne gültige Lizenz FreeSeats Geräte, sonst die lizenzierte Platzzahl.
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
		// k1: RSA 3072, SHA-256 (DER) 0b7d6f972060511902055484689029180a499289300d24d132471d5248f22465, erzeugt 2026-11-29
		{ QStringLiteral("k1"), QByteArrayLiteral(
						  "-----BEGIN PUBLIC KEY-----\n"
						  "MIIBojANBgkqhkiG9w0BAQEFAAOCAY8AMIIBigKCAYEAqS2OdHC8oOGzWKjJ6KJ3\n"
						  "Ss1OBzdJCanWdNuLgY6PoX1cG3E1rPlBA53PgLBueVOPcaK0lepiYiEM3XQ2rplw\n"
						  "PL4RbiMSjrA3xjpLlC8ZEJxPuiQtaKfxQUcLrZ2qoqgKgDWJP8lFT/Iqcnb07OWS\n"
						  "GyEtUFQAY0JY2U5hlNMNQBcDnxxFwodu1NUVNOO6kNTT0t8Ku5HP9FIgDbw+hv1I\n"
						  "6s1BMCuj4yv2qQojnf30QbvAodiMhbkxHl5pLEGevniyWlNIk9I8IgcMmbIWK0VU\n"
						  "4GAo0rn9gJ05Sz4IMIS7yHSxY0ktXFf0mM/fVEjrrD7aIPhVzHl6chmZ1WX8Eure\n"
						  "dBIdHckY4lYmg9BS3ggFkuI87+UhGBLc9VDfFQA79R8eQ+eksycNQtQO22WLtjoz\n"
						  "AMX8rI/Aq4+AZ2fsfX4vwDDa/KrV/hP0e63ZVoZLYtANwkDcUIm35ycj1OxnX+W4\n"
						  "yMwG2Sr3RYuT2xPfHLF7Fu1hTlG5/9Ux09S53rvlSUX3AgMBAAE=\n"
						  "-----END PUBLIC KEY-----\n") },
	};
}

}
