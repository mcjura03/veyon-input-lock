#!/usr/bin/env bash
# Cross-Build von inputlock.dll (Windows x64) unter Linux mit MinGW-w64 (GCC, posix-Threads).
#
# Copyright (c) 2026 Julian Rahn [mcjura03]
# SPDX-License-Identifier: GPL-2.0-or-later
#
# Hintergrund: Veyon für Windows wird offiziell ebenfalls mit MinGW-w64 gebaut. Damit nicht Qt und
# Veyon komplett für Windows gebaut werden müssen, werden hier
#   - die Qt6-Header (Qt 6.4, Ubuntu 24.04) und die Veyon-Header verwendet,
#   - moc/rcc des Linux-Qt ausgeführt und
#   - Import-Bibliotheken für Qt6Core/Gui/Widgets und veyon-core aus den tatsächlich
#     benötigten Symbolen erzeugt (scripts/gen-import-libs.py).
# Qt garantiert Binärkompatibilität innerhalb von Qt 6, daher läuft die DLL mit dem neueren Qt 6,
# das Veyon mitliefert.
#
# Voraussetzungen (Ubuntu 24.04):
#   sudo apt install git python3 g++-mingw-w64-x86-64-posix binutils-mingw-w64-x86-64 \
#                    qt6-base-dev qt6-base-dev-tools libqca-qt6-dev
#
# Aufruf:  scripts/build-windows-mingw.sh [VEYON_TAG]      (Standard: v4.11.3)
# Ergebnis: dist/<VEYON_TAG>/windows-x64/inputlock.dll
#
# Ab Veyon 4.11.5 lädt Veyon nur Plugins, die für genau dieselbe Version (major.minor.patch) gebaut
# wurden (exportierte Funktion veyonPluginBuildVersion()). Für jede Veyon-Version gibt es daher einen
# eigenen Arbeitsordner und Build.

set -euo pipefail

VEYON_TAG="${1:-v4.11.3}"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
WORK="$ROOT/build-windows/$VEYON_TAG"
DIST="$ROOT/dist/$VEYON_TAG/windows-x64"
SRC="$ROOT/src/inputlock"

CXX=x86_64-w64-mingw32-g++-posix
DLLTOOL=x86_64-w64-mingw32-dlltool
STRIP=x86_64-w64-mingw32-strip
QTINC=/usr/include/x86_64-linux-gnu/qt6
QTLIBEXEC=/usr/lib/qt6/libexec
QCAINC=/usr/include/Qca-qt6/QtCrypto

mkdir -p "$WORK/gen" "$WORK/obj" "$WORK/lib" "$DIST"

# 1) Veyon-Quellcode (nur Header werden benötigt, keine Submodule)
if [ ! -d "$WORK/veyon" ]; then
	git clone --depth 1 --branch "$VEYON_TAG" https://github.com/veyon/veyon.git "$WORK/veyon"
fi
VEYONINC="$WORK/veyon/core/src"

# 2) veyonconfig.h für Windows (wird sonst von CMake erzeugt)
VERSION="${VEYON_TAG#v}"
cat > "$WORK/gen/veyonconfig.h" <<EOF
#pragma once
#define VEYON_VERSION "${VERSION}"
#define VEYON_VERSION_MAJOR ${VERSION%%.*}
#define VEYON_VERSION_MINOR $(echo "$VERSION" | cut -d. -f2)
#define VEYON_VERSION_PATCH $(echo "$VERSION" | cut -d. -f3)
#define VEYON_PLUGIN_DIR "plugins"
#define VEYON_TRANSLATIONS_DIR "translations"
#define VEYON_EXECUTABLE_SUFFIX ".exe"
#define VEYON_SHARED_LIBRARY_SUFFIX ".dll"
#define CMAKE_BINARY_DIR ""
#define CMAKE_INSTALL_PREFIX ""
EOF

# 2b) Build-Version des Plugins (wie build_veyon_plugin() ab Veyon 4.11.5)
BUILDVERSION_SRC=""
if [ -f "$WORK/veyon/cmake/modules/VeyonPluginBuildVersion.cpp.in" ]; then
	BUILDVERSION_SRC="$WORK/gen/inputlock-build-version.cpp"
	sed "s/@VEYON_PLUGIN_BUILD_VERSION@/${VERSION}/" \
		"$WORK/veyon/cmake/modules/VeyonPluginBuildVersion.cpp.in" > "$BUILDVERSION_SRC"
fi

# 3) moc / rcc
MOCINC="-I$VEYONINC -I$QTINC -I$QTINC/QtCore"
"$QTLIBEXEC/moc" $MOCINC "$SRC/InputLockFeaturePlugin.h" -o "$WORK/gen/moc_InputLockFeaturePlugin.cpp"
"$QTLIBEXEC/moc" $MOCINC "$SRC/InputLockWidget.h" -o "$WORK/gen/moc_InputLockWidget.cpp"
"$QTLIBEXEC/rcc" --name inputlock "$SRC/inputlock.qrc" -o "$WORK/gen/qrc_inputlock.cpp"

# 4) kompilieren (gleiche Defines wie der Veyon-Build, zusätzlich Härtung)
CXXFLAGS=(
	-std=c++20 -O2 -fno-exceptions -Wall -Wextra -Werror
	-fstack-protector-strong -D_FORTIFY_SOURCE=2
	-DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0602
	-DQT_NO_DEBUG -DQT_SHARED -DQT_PLUGIN -DQT_CORE_LIB -DQT_GUI_LIB -DQT_WIDGETS_LIB -DQT_NETWORK_LIB
	-DQT_NO_CAST_FROM_ASCII -DQT_NO_CAST_TO_ASCII -DQT_NO_CAST_FROM_BYTEARRAY -DQT_NO_KEYWORDS
	-DQT_USE_QSTRINGBUILDER -DQT_STRICT_ITERATORS
	-DINPUTLOCK_SHOW_INDICATOR
	-I"$WORK/gen" -I"$SRC" -I"$VEYONINC"
	-isystem "$QTINC" -isystem "$QTINC/QtCore" -isystem "$QTINC/QtGui" -isystem "$QTINC/QtWidgets"
	-isystem "$QTINC/QtNetwork" -isystem "$QCAINC"
)
rm -f "$WORK/obj/"*.o
for f in "$SRC/InputLockFeaturePlugin.cpp" "$SRC/InputLockWidget.cpp" "$SRC/KeepAnEyeOnItLicense.cpp" \
         "$WORK/gen/moc_InputLockFeaturePlugin.cpp" "$WORK/gen/moc_InputLockWidget.cpp" "$WORK/gen/qrc_inputlock.cpp" \
         $BUILDVERSION_SRC; do
	"$CXX" "${CXXFLAGS[@]}" -c "$f" -o "$WORK/obj/$(basename "${f%.cpp}").o"
done

# 5) Import-Bibliotheken erzeugen
python3 "$ROOT/scripts/gen-import-libs.py" "$WORK/lib" "$WORK/obj/"*.o
for def in "$WORK/lib/"*.def; do
	"$DLLTOOL" -d "$def" -l "$WORK/lib/lib$(basename "${def%.def}").a"
done

# 6) linken (C++-Laufzeit statisch, ASLR/DEP aktiv)
"$CXX" -shared -o "$WORK/inputlock.dll" "$WORK/obj/"*.o \
	-L"$WORK/lib" -lveyon-core -llibqca-qt6 -lQt6Widgets -lQt6Gui -lQt6Core -liphlpapi \
	-fstack-protector-strong -static-libgcc -static-libstdc++ \
	-Wl,-Bstatic -lssp -lwinpthread -Wl,-Bdynamic \
	-Wl,--no-undefined -Wl,--dynamicbase -Wl,--nxcompat -Wl,--high-entropy-va

"$STRIP" --strip-unneeded -o "$DIST/inputlock.dll" "$WORK/inputlock.dll"
( cd "$DIST" && sha256sum inputlock.dll > inputlock.dll.sha256 )
echo "Fertig: $DIST/inputlock.dll"
