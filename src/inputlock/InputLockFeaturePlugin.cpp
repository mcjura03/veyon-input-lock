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

#include <QCoreApplication>

#include "InputLockFeaturePlugin.h"
#include "InputLockWidget.h"
#include "ComputerControlInterface.h"
#include "FeatureWorkerManager.h"
#include "PlatformCoreFunctions.h"
#include "PlatformInputDeviceFunctions.h"
#include "PlatformSessionFunctions.h"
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

		sendFeatureMessage(FeatureMessage{featureUid, FeatureCommand::StartLock}, lockControlInterfaces);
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
