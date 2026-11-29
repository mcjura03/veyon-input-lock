/*
 * KeepAnEyeOnItLicense.cpp - Jahreslizenzen pro Lehrer-PC für die KeepAnEyeOnIT-Add-ons
 *
 * Copyright (c) 2026 Julian Rahn [mcjura03]
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Identische Kopie in allen drei Add-ons, siehe KeepAnEyeOnItLicense.h.
 */

#if defined(_WIN32)
// vor allen Qt-Headern, die windows.h einbinden
#include <winsock2.h>
#include <ws2ipdef.h>
#include <iphlpapi.h>
#include <netioapi.h>
#endif

#include "KeepAnEyeOnItLicense.h"
#include "KeepAnEyeOnItLicenseKeys.h"

#include <algorithm>
#include <limits>

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSysInfo>
#include <QtCrypto>

#if defined(Q_OS_WIN)
#include <QSettings>
#include <QUuid>
#elif defined(Q_OS_LINUX)
#include <cstring>
#include <linux/ethtool.h>
#include <linux/sockios.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

namespace KeepAnEyeOnItLicense {

namespace {

const char* const Header = "KEEPANEYEONIT-LIZENZ-1";
constexpr qint64 MaxFileSize = 64 * 1024;
constexpr qint64 ReloadIntervalMs = 60 * 1000;
constexpr int MaxFiles = 100;

QString macFromBytes(const unsigned char* bytes, int length)
{
	if (length != 6)
	{
		return {};
	}
	return normalizedMac(QString::fromLatin1(QByteArray(reinterpret_cast<const char*>(bytes), length).toHex()));
}

QString dateText(const QDate& date)
{
	return date.toString(QStringLiteral("dd.MM.yyyy"));
}

#if defined(Q_OS_WIN)
/** Fest eingebaut: am PCI-, SD- oder ACPI-Bus (nicht USB, Bluetooth, Hyper-V, virtuell). */
bool isBuiltinBus(const QString& pnpInstanceId)
{
	const auto id = pnpInstanceId.toUpper();
	return id.startsWith(QStringLiteral("PCI\\")) || id.startsWith(QStringLiteral("SD\\"))
		   || id.startsWith(QStringLiteral("ACPI\\"));
}
#elif defined(Q_OS_LINUX)
QByteArray readSysFile(const QString& path)
{
	QFile file(path);
	return file.open(QFile::ReadOnly) ? file.read(256).trimmed() : QByteArray();
}

QString permanentLinuxAddress(const QString& interfaceName)
{
	const auto name = interfaceName.toLocal8Bit();
	if (name.isEmpty() || name.size() >= IFNAMSIZ)
	{
		return {};
	}
	alignas(ethtool_perm_addr) unsigned char buffer[sizeof(ethtool_perm_addr) + 32] = {};
	auto* request = reinterpret_cast<ethtool_perm_addr*>(buffer);
	request->cmd = ETHTOOL_GPERMADDR;
	request->size = 32;
	ifreq ifr;
	std::memset(&ifr, 0, sizeof(ifr));
	std::memcpy(ifr.ifr_name, name.constData(), size_t(name.size()));
	ifr.ifr_data = reinterpret_cast<char*>(buffer);
	const int fd = ::socket(AF_INET, SOCK_DGRAM, 0);
	if (fd < 0)
	{
		return {};
	}
	const bool ok = ::ioctl(fd, SIOCETHTOOL, &ifr) == 0;
	::close(fd);
	return ok ? macFromBytes(buffer + sizeof(ethtool_perm_addr), int(request->size)) : QString();
}
#endif

}



QByteArray signedMessage(const QByteArray& payload)
{
	QByteArray message(Header);
	message.append('\n');
	message.append(payload);
	return message;
}



bool split(const QByteArray& text, QByteArray* payload, QByteArray* signature)
{
	if (text.size() > MaxFileSize)
	{
		return false;
	}
	QList<QByteArray> content;
	const auto lines = text.split('\n');
	for (const auto& rawLine : lines)
	{
		const auto line = rawLine.trimmed();
		if (line.isEmpty() == false && line.startsWith('#') == false)
		{
			content.append(line);
		}
	}
	if (content.size() != 3 || content.at(0) != QByteArray(Header))
	{
		return false;
	}
	const auto decodedPayload = QByteArray::fromBase64Encoding(content.at(1), QByteArray::AbortOnBase64DecodingErrors);
	const auto decodedSignature = QByteArray::fromBase64Encoding(content.at(2), QByteArray::AbortOnBase64DecodingErrors);
	if (!decodedPayload || !decodedSignature || decodedPayload.decoded.isEmpty() || decodedSignature.decoded.isEmpty())
	{
		return false;
	}
	*payload = decodedPayload.decoded;
	*signature = decodedSignature.decoded;
	return true;
}



bool parsePayload(const QByteArray& payload, License* license)
{
	QJsonParseError error{};
	const auto document = QJsonDocument::fromJson(payload, &error);
	if (error.error != QJsonParseError::NoError || document.isObject() == false)
	{
		return false;
	}
	const auto object = document.object();
	if (object.value(QStringLiteral("v")).toInt() != 1)
	{
		return false;
	}

	License result;
	result.id = object.value(QStringLiteral("id")).toString().trimmed();
	result.keyId = object.value(QStringLiteral("kid")).toString().trimmed();
	result.licensee = object.value(QStringLiteral("licensee")).toString().trimmed();
	result.computer = object.value(QStringLiteral("computer")).toString().trimmed();

	const auto macs = object.value(QStringLiteral("macs")).toArray();
	for (const auto& value : macs)
	{
		const auto mac = normalizedMac(value.toString());
		if (mac.isEmpty() == false && result.macs.contains(mac) == false)
		{
			result.macs.append(mac);
		}
	}

	const auto seats = object.value(QStringLiteral("seats")).toObject();
	for (auto it = seats.constBegin(); it != seats.constEnd(); ++it)
	{
		const int count = it.value().toInt(-1);
		if (count < 0 || count > MaxSeats || it.value().isDouble() == false)
		{
			return false;
		}
		result.seats.insert(it.key(), count);
	}

	result.issued = QDate::fromString(object.value(QStringLiteral("issued")).toString(), Qt::ISODate);
	result.validFrom = QDate::fromString(object.value(QStringLiteral("validFrom")).toString(), Qt::ISODate);
	result.validUntil = QDate::fromString(object.value(QStringLiteral("validUntil")).toString(), Qt::ISODate);

	if (result.id.isEmpty() || result.id.size() > 64 || result.keyId.isEmpty() || result.keyId.size() > 32
		|| result.macs.isEmpty() || result.seats.isEmpty()
		|| result.validFrom.isValid() == false || result.validUntil.isValid() == false
		|| result.validFrom > result.validUntil)
	{
		return false;
	}

	*license = result;
	return true;
}



State verifySignature(const QByteArray& payload, const QByteArray& signature, const QString& keyId,
					  const QMap<QString, QByteArray>& publicKeys)
{
	const auto pem = publicKeys.value(keyId);
	if (pem.isEmpty())
	{
		return State::UnknownKey;
	}
	QCA::ConvertResult result = QCA::ErrorDecode;
	auto key = QCA::PublicKey::fromPEM(QString::fromLatin1(pem), &result);
	if (result != QCA::ConvertGood || key.isNull() || key.canVerify() == false || key.bitSize() < 3072)
	{
		return State::UnknownKey;
	}
	if (key.verifyMessage(QCA::MemoryRegion(signedMessage(payload)), signature, QCA::EMSA3_SHA512) == false)
	{
		return State::BadSignature;
	}
	return State::Valid;
}



State check(const QByteArray& text, const QMap<QString, QByteArray>& publicKeys, const QStringList& localMacs,
			const QDate& today, License* license)
{
	QByteArray payload;
	QByteArray signature;
	License parsed;
	if (split(text, &payload, &signature) == false || parsePayload(payload, &parsed) == false)
	{
		return State::Invalid;
	}
	if (license)
	{
		*license = parsed;
	}

	const auto signatureState = verifySignature(payload, signature, parsed.keyId, publicKeys);
	if (signatureState != State::Valid)
	{
		return signatureState;
	}

	const bool thisComputer = std::any_of(parsed.macs.cbegin(), parsed.macs.cend(),
										  [&localMacs](const QString& mac) { return localMacs.contains(mac); });
	if (thisComputer == false)
	{
		return State::OtherComputer;
	}
	if (today < parsed.validFrom)
	{
		return State::NotYetValid;
	}
	if (today > parsed.validUntil)
	{
		return State::Expired;
	}
	return State::Valid;
}



QString normalizedMac(const QString& mac)
{
	QString hex;
	for (const auto c : mac)
	{
		if (c == QLatin1Char(':') || c == QLatin1Char('-') || c == QLatin1Char('.') || c == QLatin1Char(' '))
		{
			continue;
		}
		hex.append(c.toUpper());
	}
	if (hex.size() != 12)
	{
		return {};
	}
	bool ok = false;
	const auto value = hex.toULongLong(&ok, 16);
	const auto firstOctet = (value >> 40) & 0xff;
	// keine Null-, Broadcast-, Multicast- oder lokal vergebenen (z. B. zufälligen WLAN-) Adressen
	if (ok == false || value == 0 || value == 0xffffffffffffULL || (firstOctet & 0x01) || (firstOctet & 0x02))
	{
		return {};
	}
	QStringList parts;
	for (int i = 0; i < 12; i += 2)
	{
		parts.append(hex.mid(i, 2));
	}
	return parts.join(QLatin1Char(':'));
}



QStringList builtinMacs()
{
	QStringList result;
#if defined(Q_OS_WIN)
	PMIB_IF_TABLE2 table = nullptr;
	if (GetIfTable2(&table) != NO_ERROR || table == nullptr)
	{
		return result;
	}
	for (ULONG i = 0; i < table->NumEntries; ++i)
	{
		const MIB_IF_ROW2& row = table->Table[i];
		if (row.InterfaceAndOperStatusFlags.HardwareInterface == false
			|| row.InterfaceAndOperStatusFlags.FilterInterface
			|| row.InterfaceAndOperStatusFlags.EndPointInterface
			|| (row.Type != IF_TYPE_ETHERNET_CSMACD && row.Type != IF_TYPE_IEEE80211))
		{
			continue;
		}
		const QUuid guid(row.InterfaceGuid);
		const QString key = QStringLiteral("HKEY_LOCAL_MACHINE\\SYSTEM\\CurrentControlSet\\Control\\Network\\"
										   "{4D36E972-E325-11CE-BFC1-08002BE10318}\\")
							+ guid.toString(QUuid::WithBraces).toUpper() + QStringLiteral("\\Connection");
		const auto pnpInstanceId = QSettings(key, QSettings::NativeFormat).value(QStringLiteral("PnPInstanceId")).toString();
		if (isBuiltinBus(pnpInstanceId) == false)
		{
			continue;
		}
		// dauerhafte (eingebrannte) Adresse, nicht die aktuelle, die Windows im WLAN zufällig wählen kann
		const auto mac = macFromBytes(row.PermanentPhysicalAddress, int(row.PhysicalAddressLength));
		if (mac.isEmpty() == false && result.contains(mac) == false)
		{
			result.append(mac);
		}
	}
	FreeMibTable(table);
#elif defined(Q_OS_LINUX)
	const QDir net(QStringLiteral("/sys/class/net"));
	const auto names = net.entryList(QDir::Dirs | QDir::NoDotAndDotDot | QDir::System, QDir::Name);
	for (const auto& name : names)
	{
		const auto base = net.filePath(name);
		const QFileInfo device(base + QStringLiteral("/device"));
		// ohne "device" ist der Adapter virtuell (Bridge, VPN, Docker, …); USB-Adapter zählen nicht
		if (device.exists() == false || device.canonicalFilePath().contains(QStringLiteral("/usb"))
			|| readSysFile(base + QStringLiteral("/type")) != QByteArray("1"))
		{
			continue;
		}
		auto mac = permanentLinuxAddress(name);
		if (mac.isEmpty() && readSysFile(base + QStringLiteral("/addr_assign_type")) == QByteArray("0"))
		{
			mac = normalizedMac(QString::fromLatin1(readSysFile(base + QStringLiteral("/address"))));
		}
		if (mac.isEmpty() == false && result.contains(mac) == false)
		{
			result.append(mac);
		}
	}
#endif
	std::sort(result.begin(), result.end());
	return result;
}



QString licenseDirectory()
{
#if defined(Q_OS_WIN)
	return QDir::fromNativeSeparators(qEnvironmentVariable("ProgramData", QStringLiteral("C:\\ProgramData")))
		   + QStringLiteral("/Veyon/Lizenzen");
#else
	return QStringLiteral("/etc/veyon/lizenzen");
#endif
}



QByteArray requestText()
{
	QJsonArray macs;
	const auto localMacs = builtinMacs();
	for (const auto& mac : localMacs)
	{
		macs.append(mac);
	}
	const QJsonObject request{
		{ QStringLiteral("type"), QStringLiteral("keepaneyeonit-lizenzanfrage") },
		{ QStringLiteral("v"), 1 },
		{ QStringLiteral("computer"), QSysInfo::machineHostName() },
		{ QStringLiteral("macs"), macs },
		{ QStringLiteral("os"), QSysInfo::prettyProductName() },
		{ QStringLiteral("created"), QDate::currentDate().toString(Qt::ISODate) },
	};
	return QJsonDocument(request).toJson(QJsonDocument::Indented);
}



bool installFile(const QString& sourcePath, QString* message)
{
	QFile source(sourcePath);
	if (source.open(QFile::ReadOnly) == false || source.size() > MaxFileSize)
	{
		*message = QStringLiteral("%1 kann nicht gelesen werden.").arg(QDir::toNativeSeparators(sourcePath));
		return false;
	}
	const auto text = source.readAll();
	License license;
	const auto keys = publicKeys();
	const auto state = check(text, keys, builtinMacs(), QDate::currentDate(), &license);
	if (keys.isEmpty() == false && state != State::Valid && state != State::NotYetValid)
	{
		*message = QStringLiteral("Lizenz nicht installiert: %1.").arg(stateText(state));
		if (state == State::OtherComputer)
		{
			*message += QStringLiteral(" Sie gilt für %1 (%2).").arg(license.computer, license.macs.join(QStringLiteral(", ")));
		}
		return false;
	}
	if (license.id.isEmpty())
	{
		*message = QStringLiteral("Lizenz nicht installiert: %1.").arg(stateText(State::Invalid));
		return false;
	}
	const QString directory = licenseDirectory();
	QString fileName = license.id;
	for (auto& c : fileName)
	{
		if (c.isLetterOrNumber() == false && c != QLatin1Char('-') && c != QLatin1Char('_') && c != QLatin1Char('.'))
		{
			c = QLatin1Char('_');
		}
	}
	const QString target = directory + QLatin1Char('/') + fileName + QStringLiteral(".lic");
	QFile output(target);
	if (QDir().mkpath(directory) == false || output.open(QFile::WriteOnly | QFile::Truncate) == false
		|| output.write(text) != text.size())
	{
		*message = QStringLiteral("%1 kann nicht geschrieben werden. Bitte als Administrator bzw. root ausführen.")
					   .arg(QDir::toNativeSeparators(target));
		return false;
	}
	*message = QStringLiteral("Lizenz %1 installiert: %2").arg(license.id, QDir::toNativeSeparators(target));
	return true;
}



QString commandLineHelp()
{
	return QStringLiteral("Lizenz dieses Lehrer-PCs anzeigen (license), Lizenzanfrage erstellen (license request [datei]) "
						  "oder Lizenzdatei installieren (license install <datei>)");
}



bool commandLine(const QString& product, const QStringList& arguments, QString* output)
{
	if (arguments.isEmpty())
	{
		*output = Store(product).details();
		return true;
	}
	const auto command = arguments.first();
	if (command == QStringLiteral("request") && arguments.size() <= 2)
	{
		const auto text = requestText();
		if (arguments.size() == 1)
		{
			*output = QString::fromUtf8(text).trimmed();
			return true;
		}
		QFile file(arguments.at(1));
		if (file.open(QFile::WriteOnly | QFile::Truncate) == false || file.write(text) != text.size())
		{
			*output = QStringLiteral("%1 kann nicht geschrieben werden.").arg(QDir::toNativeSeparators(arguments.at(1)));
			return false;
		}
		*output = QStringLiteral("Lizenzanfrage gespeichert: %1 – bitte an kontakt@keepaneyeonit.de senden.")
					  .arg(QDir::toNativeSeparators(arguments.at(1)));
		return true;
	}
	if (command == QStringLiteral("install") && arguments.size() == 2)
	{
		return installFile(arguments.at(1), output);
	}
	*output = QStringLiteral("Aufruf: license | license request [datei] | license install <datei>");
	return false;
}



QString stateText(State state)
{
	switch (state)
	{
	case State::Valid: return QStringLiteral("gültig");
	case State::NotYetValid: return QStringLiteral("noch nicht gültig");
	case State::Expired: return QStringLiteral("abgelaufen");
	case State::OtherComputer: return QStringLiteral("für einen anderen Rechner ausgestellt");
	case State::UnknownKey: return QStringLiteral("unbekannter Lizenzschlüssel");
	case State::BadSignature: return QStringLiteral("Signatur ungültig (Datei verändert?)");
	case State::Invalid: break;
	}
	return QStringLiteral("keine gültige Lizenzdatei");
}



QString productName(const QString& product)
{
	if (product == inputLockProduct())
	{
		return QStringLiteral("Eingaben sperren (InputLock)");
	}
	if (product == printerControlProduct())
	{
		return QStringLiteral("Drucker sperren (PrinterControl)");
	}
	if (product == classroomProduct())
	{
		return QStringLiteral("KeepAnEyeOnIT (Tablets und BYOD)");
	}
	return product;
}



QList<int> allowedTargets(const QStringList& names, const QList<bool>& active, int activeElsewhere, int seats,
						  int* refused)
{
	QList<int> result;
	QList<int> inactive;
	for (int i = 0; i < names.size(); ++i)
	{
		if (i < active.size() && active.at(i))
		{
			result.append(i);
		}
		else
		{
			inactive.append(i);
		}
	}
	std::stable_sort(inactive.begin(), inactive.end(), [&names](int a, int b) {
		return names.at(a).compare(names.at(b), Qt::CaseInsensitive) < 0;
	});
	qint64 used = qint64(qMax(0, activeElsewhere)) + result.size();
	int left = 0;
	for (const int index : std::as_const(inactive))
	{
		if (used < seats)
		{
			result.append(index);
			++used;
		}
		else
		{
			++left;
		}
	}
	if (refused)
	{
		*refused = left;
	}
	return result;
}



Store::Store(const QString& product) :
	m_product(product),
	m_directory(licenseDirectory()),
	m_publicKeys(publicKeys())
{
}



bool Store::enforced() const
{
	return m_publicKeys.isEmpty() == false;
}



QDate Store::today() const
{
	return m_test ? m_today : QDate::currentDate();
}



void Store::setTestEnvironment(const QString& directory, const QMap<QString, QByteArray>& publicKeys,
							   const QStringList& macs, const QDate& today)
{
	m_test = true;
	m_directory = directory;
	m_publicKeys = publicKeys;
	m_macs = macs;
	m_today = today;
	reload();
}



void Store::refresh()
{
	if (m_loaded.isValid() == false || m_loaded.hasExpired(ReloadIntervalMs))
	{
		reload();
	}
}



void Store::reload()
{
	if (m_test == false)
	{
		m_macs = builtinMacs();
	}
	m_entries.clear();
	const QDir directory(m_directory);
	const auto files = directory.entryInfoList({ QStringLiteral("*.lic") }, QDir::Files | QDir::Readable, QDir::Name);
	for (const auto& info : files)
	{
		if (m_entries.size() >= MaxFiles)
		{
			break;
		}
		Entry entry;
		entry.file = info.fileName();
		QFile file(info.filePath());
		if (info.size() <= MaxFileSize && file.open(QFile::ReadOnly))
		{
			entry.state = check(file.read(MaxFileSize + 1), m_publicKeys, m_macs, today(), &entry.license);
		}
		m_entries.append(entry);
	}
	m_loaded.start();
}



bool Store::best(Entry* entry)
{
	refresh();
	int bestSeats = -1;
	for (const auto& candidate : std::as_const(m_entries))
	{
		const int count = candidate.license.seats.value(m_product, 0);
		if (candidate.state == State::Valid && count > 0 && count > bestSeats)
		{
			bestSeats = count;
			if (entry)
			{
				*entry = candidate;
			}
		}
	}
	return bestSeats > 0;
}



int Store::seats()
{
	if (enforced() == false)
	{
		return std::numeric_limits<int>::max();
	}
	Entry entry;
	return best(&entry) ? qMax(FreeSeats, entry.license.seats.value(m_product)) : FreeSeats;
}



QList<Entry> Store::entries()
{
	refresh();
	return m_entries;
}



QString Store::summary()
{
	if (enforced() == false)
	{
		return QStringLiteral("%1: Lizenzprüfung in diesem Build nicht aktiv – keine Begrenzung.").arg(productName(m_product));
	}
	Entry entry;
	if (best(&entry) == false)
	{
		return QStringLiteral("%1: keine gültige Lizenz auf diesem Rechner – %2 Geräte gleichzeitig frei nutzbar.")
			.arg(productName(m_product)).arg(FreeSeats);
	}
	auto text = QStringLiteral("%1: Lizenz %2 – %3 Geräte gleichzeitig, gültig bis %4.")
					.arg(productName(m_product), entry.license.id)
					.arg(qMax(FreeSeats, entry.license.seats.value(m_product)))
					.arg(dateText(entry.license.validUntil));
	const auto daysLeft = today().daysTo(entry.license.validUntil);
	if (daysLeft <= WarningDays)
	{
		text += QStringLiteral(" Läuft in %1 Tagen ab – bitte rechtzeitig verlängern.").arg(daysLeft);
	}
	return text;
}



QString Store::details()
{
	QStringList lines{ summary(), QString(),
					   QStringLiteral("Lizenzordner: %1").arg(QDir::toNativeSeparators(m_directory)),
					   QStringLiteral("Eingebaute Netzwerkadapter: %1").arg(m_macs.isEmpty() ? QStringLiteral("keine gefunden")
																							  : m_macs.join(QStringLiteral(", "))) };
	const auto all = entries();
	if (all.isEmpty())
	{
		lines.append(QStringLiteral("Keine Lizenzdatei (*.lic) gefunden."));
	}
	for (const auto& entry : all)
	{
		lines.append(QString());
		lines.append(QStringLiteral("%1: %2").arg(entry.file, stateText(entry.state)));
		if (entry.license.id.isEmpty())
		{
			continue;
		}
		QStringList seats;
		for (auto it = entry.license.seats.constBegin(); it != entry.license.seats.constEnd(); ++it)
		{
			seats.append(QStringLiteral("%1: %2").arg(productName(it.key())).arg(it.value()));
		}
		lines.append(QStringLiteral("  Lizenz %1 für %2, Rechner %3").arg(entry.license.id, entry.license.licensee,
																			 entry.license.computer));
		lines.append(QStringLiteral("  gültig %1 bis %2").arg(dateText(entry.license.validFrom),
															  dateText(entry.license.validUntil)));
		lines.append(QStringLiteral("  Plätze: %1").arg(seats.join(QStringLiteral(", "))));
	}
	return lines.join(QLatin1Char('\n'));
}

}
