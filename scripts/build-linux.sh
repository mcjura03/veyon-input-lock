#!/usr/bin/env bash
# Baut inputlock.so für Linux innerhalb des Veyon-Quellbaums.
#
# Copyright (c) 2026 Julian Rahn [mcjura03]
# SPDX-License-Identifier: GPL-2.0-or-later
#
# Voraussetzungen (Beispiel Ubuntu 24.04): die Pakete aus
#   veyon/.ci/linux.ubuntu.24.04/Dockerfile  (Qt6, QCA, X11, OpenSSL, ...)
#
# Aufruf:  scripts/build-linux.sh [VEYON_TAG]      (Standard: v4.11.3)
# Ergebnis: dist/<VEYON_TAG>/linux/inputlock.so
#
# Ab Veyon 4.11.5 lädt Veyon nur Plugins, die für genau dieselbe Version (major.minor.patch) gebaut
# wurden. Für jede Veyon-Version wird deshalb ein eigener Arbeitsordner und Build verwendet.

set -euo pipefail

VEYON_TAG="${1:-v4.11.3}"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
WORK="$ROOT/build-linux/$VEYON_TAG"
DIST="$ROOT/dist/$VEYON_TAG/linux"

mkdir -p "$WORK" "$DIST"

if [ ! -d "$WORK/veyon" ]; then
	git clone --depth 1 --branch "$VEYON_TAG" https://github.com/veyon/veyon.git "$WORK/veyon"
	git -C "$WORK/veyon" submodule update --init --recursive --depth 1
fi

rm -rf "$WORK/veyon/plugins/inputlock"
cp -r "$ROOT/src/inputlock" "$WORK/veyon/plugins/inputlock"

CI_COMMIT_TAG="$VEYON_TAG" cmake -S "$WORK/veyon" -B "$WORK/build" -G Ninja \
	-DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr
ninja -C "$WORK/build" inputlock

strip --strip-unneeded -o "$DIST/inputlock.so" "$WORK/build/plugins/inputlock/inputlock.so"
( cd "$DIST" && sha256sum inputlock.so > inputlock.so.sha256 )
echo "Fertig: $DIST/inputlock.so"
