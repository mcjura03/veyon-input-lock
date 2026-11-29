# Veyon-Add-on "Eingaben sperren" (InputLock)
# Copyright (c) 2026 Julian Rahn [mcjura03]
# SPDX-License-Identifier: GPL-2.0-or-later
#
# Wird innerhalb des Veyon-Quellbaums gebaut: diesen Ordner nach veyon/plugins/inputlock kopieren.

include(BuildVeyonPlugin)

# Auf OFF setzen, wenn auf den Schülerrechnern KEIN Hinweis eingeblendet werden soll
option(INPUTLOCK_SHOW_INDICATOR "Show a small 'input locked' badge on locked computers" ON)

build_veyon_plugin(inputlock
	NAME InputLock
	SOURCES
	InputLockFeaturePlugin.cpp InputLockFeaturePlugin.h
	InputLockWidget.cpp InputLockWidget.h
	KeepAnEyeOnItLicense.cpp KeepAnEyeOnItLicense.h KeepAnEyeOnItLicenseKeys.h
	inputlock.qrc)

if(VEYON_BUILD_WINDOWS)
	target_link_libraries(inputlock PRIVATE -liphlpapi)
endif()

if(INPUTLOCK_SHOW_INDICATOR)
	target_compile_definitions(inputlock PRIVATE INPUTLOCK_SHOW_INDICATOR)
endif()
