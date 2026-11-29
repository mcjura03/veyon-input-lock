/*
 * InputLockFeaturePlugin.cpp - Feature-Plugin: Eingabegeräte sperren, Bildschirm bleibt sichtbar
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

#include <algorithm>

#include <QCoreApplication>
#include <QMessageBox>
#include <QTimer>
#include <QWeakPointer>

#include "InputLockFeaturePlugin.h"
#include "InputLockWidget.h"
#include "CommandLineIO.h"
#include "ComputerControlInterface.h"
#include "FeatureWorkerManager.h"
#include "PlatformCoreFunctions.h"
#include "PlatformInputDeviceFunctions.h"
#include "PlatformSessionFunctions.h"
#include "VeyonMasterInterface.h"
#include "VeyonServerInterface.h"


InputLockFeaturePlugin::InputLockFeaturePlugin(QObject* parent) :
	QObject(parent),
	m_inputLockFeature(QStringLiteral("InputLock"),
					   Feature::Flag::Mode | Feature::Flag::AllComponents,
					   Feature::Uid("73031325-bb4b-429e-81e6-bcfc4e369b79"),
					   Feature::Uid(),
					   tr("Eingaben sperren"), tr("Eingaben freigeben"),
					   tr("Sperrt Tastatur und Maus der ausgewählten Computer. "
						  "Anders als bei der Bildschirmsperre bleibt der Bildschirm "
						  "unverändert und live sichtbar (z. B. für Videos oder Präsentationen)."),
					   QStringLiteral(":/inputlock/input-lock.png")),
	m_features({m_inputLockFeature})
{
	if (VeyonCore::component() == VeyonCore::Component::Service)
	{
		// Sicherheitsnetz: falls ein Worker abgestürzt ist, beim Dienststart Eingaben wieder freigeben
		connect(VeyonCore::instance(), &VeyonCore::initialized, this, []() {
			VeyonCore::platform().inputDeviceFunctions().enableInputDevices();
		});
	}
}



InputLockFeaturePlugin::~InputLockFeaturePlugin()
{
	delete m_lockWidget;
}



ComputerControlInterfaceList InputLockFeaturePlugin::licensedTargets(const ComputerControlInterfaceList& targets,
																	 const ComputerControlInterfaceList& allComputers,
																	 ComputerControlInterfaceList* refused)
{
	const auto isLocked = [this](const ComputerControlInterface::Pointer& computer) {
		return computer->activeFeatures().contains(m_inputLockFeature.uid());
	};

	QStringList names;
	QList<bool> active;
	for (const auto& computer : targets)
	{
		names.append(computer->computerName());
		active.append(isLocked(computer));
	}
	int lockedElsewhere = 0;
	for (const auto& computer : allComputers)
	{
		if (targets.contains(computer) == false && isLocked(computer))
		{
			++lockedElsewhere;
		}
	}

	const auto allowed = KeepAnEyeOnItLicense::allowedTargets(names, active, lockedElsewhere, m_license.seats());
	ComputerControlInterfaceList result;
	for (int i = 0; i < targets.size(); ++i)
	{
		if (allowed.contains(i))
		{
			result.append(targets.at(i));
		}
		else if (refused)
		{
			refused->append(targets.at(i));
		}
	}
	return result;
}



bool InputLockFeaturePlugin::startFeature(VeyonMasterInterface& master, const Feature& feature,
										  const ComputerControlInterfaceList& computerControlInterfaces)
{
	if (feature.uid() != m_inputLockFeature.uid())
	{
		return false;
	}

	// den Lehrerrechner selbst nie sperren
	auto targets = computerControlInterfaces;
	targets.removeLocalHostInterfaces();

	ComputerControlInterfaceList refused;
	const auto licensed = licensedTargets(targets, master.allComputerControlInterfaces(), &refused);
	sendFeatureMessage(FeatureMessage{feature.uid(), FeatureCommand::StartLock}, licensed);

	if (refused.isEmpty())
	{
		return true;
	}

	// Veyon Master merkt sich die Sperre danach als gewünschten Modus aller ausgewählten Geräte und würde
	// sie bei "Modus erzwingen" immer wieder anfordern: für die ausgelassenen Geräte zurücknehmen.
	QList<QWeakPointer<ComputerControlInterface>> left;
	QStringList names;
	for (const auto& computer : std::as_const(refused))
	{
		left.append(computer.toWeakRef());
		names.append(computer->computerName());
	}
	const auto featureUid = feature.uid();
	QTimer::singleShot(0, this, [left, featureUid]() {
		for (const auto& weak : left)
		{
			const auto computer = weak.toStrongRef();
			if (computer && computer->designatedModeFeature() == featureUid)
			{
				computer->setDesignatedModeFeature(Feature::Uid());
			}
		}
	});

	vWarning() << "InputLock: license allows" << m_license.seats() << "locked computers, not locking" << names;

	// höchstens ein Hinweis alle 10 Sekunden, nicht blockierend
	if (m_lastLicenseNotice.isValid() && m_lastLicenseNotice.hasExpired(10000) == false)
	{
		return true;
	}
	m_lastLicenseNotice.start();
	std::sort(names.begin(), names.end());
	const QString shown = names.mid(0, 10).join(QStringLiteral(", ")) + (names.size() > 10 ? QStringLiteral(", …") : QString());
	auto* box = new QMessageBox(QMessageBox::Information, tr("Eingaben sperren"),
								tr("Die Lizenz dieses Lehrer-PCs erlaubt %1 gleichzeitig gesperrte Geräte. "
								   "%2 Gerät(e) wurden nicht gesperrt: %3")
									.arg(m_license.seats()).arg(refused.size()).arg(shown),
								QMessageBox::Ok, master.mainWindow());
	box->setInformativeText(m_license.summary());
	box->setAttribute(Qt::WA_DeleteOnClose);
	box->setModal(false);
	box->show();

	return true;
}



bool InputLockFeaturePlugin::controlFeature(Feature::Uid featureUid, Operation operation,
											const QVariantMap& arguments,
											const ComputerControlInterfaceList& computerControlInterfaces)
{
	Q_UNUSED(arguments)

	if (hasFeature(featureUid) == false)
	{
		return false;
	}

	if (operation == Operation::Start)
	{
		// den Lehrerrechner selbst nie sperren
		auto lockControlInterfaces = computerControlInterfaces;
		lockControlInterfaces.removeLocalHostInterfaces();

		// ohne Veyon Master (z. B. veyon-cli): Lizenzgrenze nur innerhalb der übergebenen Geräte
		sendFeatureMessage(FeatureMessage{featureUid, FeatureCommand::StartLock},
						   licensedTargets(lockControlInterfaces, {}, nullptr));
		return true;
	}

	if (operation == Operation::Stop)
	{
		sendFeatureMessage(FeatureMessage{featureUid, FeatureCommand::StopLock}, computerControlInterfaces);
		return true;
	}

	return false;
}



bool InputLockFeaturePlugin::handleFeatureMessage(VeyonServerInterface& server,
												  const MessageContext& messageContext,
												  const FeatureMessage& message)
{
	Q_UNUSED(messageContext)

	if (message.featureUid() != m_inputLockFeature.uid())
	{
		return false;
	}

	if (message.command<FeatureCommand>() == FeatureCommand::StopLock)
	{
		if (server.featureWorkerManager().isWorkerRunning(message.featureUid()))
		{
			server.featureWorkerManager().sendMessageToManagedSystemWorker(message);
		}
		return true;
	}

	if (VeyonCore::platform().sessionFunctions().currentSessionHasUser() == false)
	{
		vDebug() << "not locking input devices since not running in a user session";
		return true;
	}

	// an den Worker-Prozess in der Benutzersitzung weiterleiten
	server.featureWorkerManager().sendMessageToManagedSystemWorker(message);

	return true;
}



bool InputLockFeaturePlugin::handleFeatureMessage(VeyonWorkerInterface& worker, const FeatureMessage& message)
{
	Q_UNUSED(worker)

	if (message.featureUid() != m_inputLockFeature.uid())
	{
		return false;
	}

	switch (message.command<FeatureCommand>())
	{
	case FeatureCommand::StartLock:
		if (m_lockWidget == nullptr)
		{
			VeyonCore::platform().coreFunctions().disableScreenSaver();
			m_lockWidget = new InputLockWidget;
		}
		return true;

	case FeatureCommand::StopLock:
		delete m_lockWidget;
		m_lockWidget = nullptr;

		VeyonCore::platform().coreFunctions().restoreScreenSaverSettings();

		QCoreApplication::quit();
		return true;

	default:
		break;
	}

	return false;
}



CommandLinePluginInterface::RunResult InputLockFeaturePlugin::handle_license(const QStringList& arguments)
{
	QString output;
	const bool ok = KeepAnEyeOnItLicense::commandLine(KeepAnEyeOnItLicense::inputLockProduct(), arguments, &output);
	if (ok)
	{
		CommandLineIO::print(output);
	}
	else
	{
		CommandLineIO::error(output);
	}
	return ok ? Successful : Failed;
}
