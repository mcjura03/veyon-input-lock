/*
 * InputLockFeaturePlugin.h - Deklaration des Feature-Plugins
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

#include <QElapsedTimer>

#include "CommandLinePluginInterface.h"
#include "FeatureProviderInterface.h"
#include "KeepAnEyeOnItLicense.h"

class InputLockWidget;

class InputLockFeaturePlugin : public QObject, CommandLinePluginInterface, FeatureProviderInterface, PluginInterface
{
	Q_OBJECT
	Q_PLUGIN_METADATA(IID "io.veyon.Veyon.Plugins.InputLock")
	Q_INTERFACES(PluginInterface CommandLinePluginInterface FeatureProviderInterface)
public:
	explicit InputLockFeaturePlugin(QObject* parent = nullptr);
	~InputLockFeaturePlugin() override;

	Plugin::Uid uid() const override
	{
		return Plugin::Uid{QStringLiteral("1a885f4c-a4a8-4afd-9a05-161d762e5e31")};
	}

	QVersionNumber version() const override
	{
		return QVersionNumber(1, 2);
	}

	QString name() const override
	{
		return QStringLiteral("InputLock");
	}

	QString description() const override
	{
		return tr("Tastatur und Maus sperren, ohne den Bildschirm abzudunkeln");
	}

	QString vendor() const override
	{
		return QStringLiteral("Julian Rahn [mcjura03]");
	}

	QString copyright() const override
	{
		return QStringLiteral("Julian Rahn");
	}

	// CommandLinePluginInterface: veyon-cli inputlock license [request [datei] | install <datei>]
	QString commandLineModuleName() const override
	{
		return QStringLiteral("inputlock");
	}

	QString commandLineModuleHelp() const override
	{
		return tr("Lizenz von „Eingaben sperren“ auf diesem Lehrer-PC");
	}

	QStringList commands() const override
	{
		return { QStringLiteral("license") };
	}

	QString commandHelp(const QString& command) const override
	{
		return command == QStringLiteral("license") ? KeepAnEyeOnItLicense::commandLineHelp() : QString();
	}

	const FeatureList& featureList() const override
	{
		return m_features;
	}

	bool startFeature(VeyonMasterInterface& master, const Feature& feature,
					  const ComputerControlInterfaceList& computerControlInterfaces) override;

	bool controlFeature(Feature::Uid featureUid, Operation operation, const QVariantMap& arguments,
						const ComputerControlInterfaceList& computerControlInterfaces) override;

	bool handleFeatureMessage(VeyonServerInterface& server,
							  const MessageContext& messageContext,
							  const FeatureMessage& message) override;

	bool handleFeatureMessage(VeyonWorkerInterface& worker, const FeatureMessage& message) override;

public Q_SLOTS:
	CommandLinePluginInterface::RunResult handle_license(const QStringList& arguments);

private:
	/**
	 * Lizenz: nur so viele Geräte gleichzeitig sperren, wie die Lizenz dieses Lehrer-PCs erlaubt
	 * (ohne Lizenz KeepAnEyeOnItLicense::FreeSeats). Schon gesperrte Geräte bleiben in der Liste,
	 * die übrigen kommen in Namensreihenfolge dazu. allComputers: alle Geräte des Masters, um
	 * gesperrte Geräte außerhalb der Auswahl mitzuzählen.
	 */
	ComputerControlInterfaceList licensedTargets(const ComputerControlInterfaceList& targets,
												 const ComputerControlInterfaceList& allComputers,
												 ComputerControlInterfaceList* refused);
	enum class FeatureCommand
	{
		StartLock,
		StopLock
	};

	const Feature m_inputLockFeature;
	const FeatureList m_features;

	InputLockWidget* m_lockWidget{nullptr};

	KeepAnEyeOnItLicense::Store m_license{KeepAnEyeOnItLicense::inputLockProduct()};
	QElapsedTimer m_lastLicenseNotice;

};
