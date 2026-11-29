/*
 * KeepAnEyeOnItLicense.h - Jahreslizenzen pro Lehrer-PC für die KeepAnEyeOnIT-Add-ons
 *
 * Copyright (c) 2026 Julian Rahn [mcjura03]
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Identische Kopie in: keepaneyeonit (master-plugin/androidclassroom), veyon-input-lock (src/inputlock),
 * veyon-printer-lock (src/printercontrol). Nur gemeinsam ändern (ModuleVersion erhöhen).
 *
 * Lizenzdatei (Text, per E-Mail versendbar), Zeilen mit # werden ignoriert:
 *
 *   KEEPANEYEONIT-LIZENZ-1
 *   <Base64 der Nutzdaten (JSON)>
 *   <Base64 der Signatur: RSA PKCS#1 v1.5 mit SHA-512 über "KEEPANEYEONIT-LIZENZ-1\n" + Nutzdaten>
 *
 * Nutzdaten: {"v":1,"id":"L-2026-0001","kid":"k1","licensee":"…","computer":"R204-LEHRER",
 *             "macs":["00:11:22:33:44:55"],"seats":{"inputlock":25,"printercontrol":25,"keepaneyeonit":32},
 *             "issued":"2026-11-29","validFrom":"2026-12-01","validUntil":"2027-11-30"}
 *
 * Eine Lizenz gilt auf dem Rechner, der eine der MAC-Adressen als fest eingebauten Netzwerkadapter hat
 * (dauerhafte Hardware-Adresse; USB-, virtuelle und VPN-Adapter zählen nicht). Ohne gültige Lizenz sind
 * FreeSeats Geräte frei. Entsperren/Freigeben prüft nie eine Lizenz.
 */

#pragma once

#include <QByteArray>
#include <QDate>
#include <QElapsedTimer>
#include <QList>
#include <QMap>
#include <QString>
#include <QStringList>

namespace KeepAnEyeOnItLicense {

constexpr int ModuleVersion = 1;
/** Geräte, die ohne gültige Lizenz gleichzeitig genutzt werden können. */
constexpr int FreeSeats = 5;
/** Ab so vielen Tagen vor Ablauf weist der Master auf die Verlängerung hin. */
constexpr int WarningDays = 30;
/** Höchstzahl in einer Lizenz (Schutz vor unsinnigen Werten). */
constexpr int MaxSeats = 10000;

/** Produktkennungen in "seats". */
inline QString inputLockProduct() { return QStringLiteral("inputlock"); }
inline QString printerControlProduct() { return QStringLiteral("printercontrol"); }
inline QString classroomProduct() { return QStringLiteral("keepaneyeonit"); }

struct License
{
	QString id;
	QString keyId;
	QString licensee;
	QString computer;
	QStringList macs;
	QMap<QString, int> seats;
	QDate issued;
	QDate validFrom;
	QDate validUntil;
};

enum class State
{
	Valid,
	NotYetValid,
	Expired,
	OtherComputer,
	UnknownKey,
	BadSignature,
	Invalid
};

struct Entry
{
	QString file;
	State state = State::Invalid;
	License license;
};

/** Die signierten Bytes: "KEEPANEYEONIT-LIZENZ-1\n" + Nutzdaten. */
QByteArray signedMessage(const QByteArray& payload);
/** Zerlegt den Dateiinhalt in Nutzdaten (JSON) und Signatur; false bei falschem Format. */
bool split(const QByteArray& text, QByteArray* payload, QByteArray* signature);
/** Liest die Nutzdaten; false, wenn Pflichtfelder fehlen oder ungültig sind. */
bool parsePayload(const QByteArray& payload, License* license);
/** Prüft die Signatur mit dem öffentlichen Schlüssel (PEM) zur Schlüssel-ID. */
State verifySignature(const QByteArray& payload, const QByteArray& signature, const QString& keyId,
					  const QMap<QString, QByteArray>& publicKeys);
/** Vollständige Prüfung eines Dateiinhalts für diesen Rechner und Tag. */
State check(const QByteArray& text, const QMap<QString, QByteArray>& publicKeys, const QStringList& localMacs,
			const QDate& today, License* license);

/** "AA:BB:CC:DD:EE:FF" (Großbuchstaben) oder leer, wenn keine gültige Einzel-Hardware-Adresse. */
QString normalizedMac(const QString& mac);
/** Dauerhafte MAC-Adressen der fest eingebauten Netzwerkadapter dieses Rechners (Ethernet, WLAN). */
QStringList builtinMacs();
/** %ProgramData%\Veyon\Lizenzen (Windows) bzw. /etc/veyon/lizenzen (Linux). */
QString licenseDirectory();
/** Lizenzanfrage (JSON) mit Rechnername und eingebauten MAC-Adressen, zum Versand an den Anbieter. */
QByteArray requestText();

/** Prüft eine Lizenzdatei für diesen Rechner und kopiert sie als <Lizenz-ID>.lic in licenseDirectory(). */
bool installFile(const QString& sourcePath, QString* message);
/**
 * veyon-cli <modul> license                      Lizenzstatus dieses Rechners
 * veyon-cli <modul> license request [datei]      Lizenzanfrage ausgeben bzw. speichern
 * veyon-cli <modul> license install <datei>      Lizenzdatei prüfen und installieren (Administrator/root)
 * Liefert die Ausgabe für die Konsole; false bei Fehler oder falschem Aufruf.
 */
bool commandLine(const QString& product, const QStringList& arguments, QString* output);
QString commandLineHelp();

QString stateText(State state);
QString productName(const QString& product);

/**
 * Indizes der Ziele, auf die eine Sperre angewendet wird: alle schon gesperrten, dann die übrigen in
 * Namensreihenfolge, bis zusammen mit activeElsewhere (gesperrte Geräte außerhalb der Auswahl) die
 * Platzzahl erreicht ist. *refused erhält die Zahl der ausgelassenen Ziele.
 */
QList<int> allowedTargets(const QStringList& names, const QList<bool>& active, int activeElsewhere, int seats,
						  int* refused = nullptr);

/** Lizenzen dieses Rechners für ein Produkt; liest das Verzeichnis höchstens einmal pro Minute. */
class Store
{
public:
	explicit Store(const QString& product);

	/** False in Builds ohne öffentlichen Schlüssel: dann gibt es keine Begrenzung. */
	bool enforced() const;
	/** Plätze: höchste Platzzahl aller gültigen Lizenzen, mindestens FreeSeats. */
	int seats();
	/** Die gültige Lizenz mit den meisten Plätzen für das Produkt; false, wenn es keine gibt. */
	bool best(Entry* entry);
	QList<Entry> entries();
	/** Kurztext für die Lehrkraft, z. B. "Lizenz L-2026-0001: 25 Geräte, gültig bis 30.11.2027". */
	QString summary();
	/** Ausführlicher Text (alle gefundenen Dateien) für "Lizenz anzeigen" und veyon-cli. */
	QString details();
	void reload();

	/** Nur für Tests: Verzeichnis, Schlüssel, MAC-Adressen und Datum vorgeben. */
	void setTestEnvironment(const QString& directory, const QMap<QString, QByteArray>& publicKeys,
							const QStringList& macs, const QDate& today);

private:
	void refresh();
	QDate today() const;

	QString m_product;
	QString m_directory;
	QMap<QString, QByteArray> m_publicKeys;
	QStringList m_macs;
	QDate m_today;
	bool m_test = false;
	QElapsedTimer m_loaded;
	QList<Entry> m_entries;
};

}
