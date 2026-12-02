#!/usr/bin/env bash
# Schnürt die Release-Archive aus den Builds in dist/<VEYON_TAG>/.
#
# Copyright (c) 2026 Julian Rahn [mcjura03]
# SPDX-License-Identifier: GPL-2.0-or-later
#
# Pro Veyon-Version und Plattform entsteht ein Archiv mit Plugin, kurzer Installationsanleitung
# (Kopieren), LICENSE, DISCLAIMER.md und THIRD-PARTY-NOTICES.md:
#   inputlock-<ADDON>-veyon-<VEYON>-windows-x64.zip
#   inputlock-<ADDON>-veyon-<VEYON>-linux-x86_64.tar.gz
# dazu SHA256SUMS.txt über alle Archive und Plugin-Dateien.
#
# Aufruf:  scripts/package-release.sh <ADDON_VERSION> <VEYON_TAG> [<VEYON_TAG> ...]
# Beispiel: scripts/package-release.sh 1.2.0 v4.11.0 v4.11.1 v4.11.6
# Ergebnis: dist/release-<ADDON_VERSION>/

set -euo pipefail

ADDON_VERSION="$1"
shift
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
OUT="$ROOT/dist/release-$ADDON_VERSION"
STAGE="$OUT/.stage"

# reproduzierbare Zeitstempel: Datum des letzten Commits
export SOURCE_DATE_EPOCH="${SOURCE_DATE_EPOCH:-$(git -C "$ROOT" log -1 --format=%ct)}"
export TZ=UTC

rm -rf "$OUT"
mkdir -p "$STAGE"

render() # <vorlage> <veyon-version> <ziel>
{
	sed -e "s/@ADDON_VERSION@/$ADDON_VERSION/g" -e "s/@VEYON_VERSION@/$2/g" "$1" > "$3"
}

to_windows_text() # UTF-8 mit BOM und CRLF, damit der Windows-Editor die Datei sauber anzeigt
{
	{ printf '\xef\xbb\xbf'; sed 's/$/\r/' "$1"; } > "$1.tmp"
	mv "$1.tmp" "$1"
}

for TAG in "$@"; do
	VEYON="${TAG#v}"

	# Windows
	DLL="$ROOT/dist/$TAG/windows-x64/inputlock.dll"
	[ -f "$DLL" ] || { echo "Fehlt: $DLL" >&2; exit 1; }
	NAME="inputlock-$ADDON_VERSION-veyon-$VEYON-windows-x64"
	DIR="$STAGE/$NAME"
	mkdir -p "$DIR"
	install -m 0644 "$DLL" "$DIR/inputlock.dll"
	render "$ROOT/packaging/INSTALL-windows.txt.in" "$VEYON" "$DIR/INSTALLATION.txt"
	cp "$ROOT/LICENSE" "$DIR/LICENSE.txt"
	cp "$ROOT/DISCLAIMER.md" "$ROOT/THIRD-PARTY-NOTICES.md" "$DIR/"
	for f in INSTALLATION.txt LICENSE.txt DISCLAIMER.md THIRD-PARTY-NOTICES.md; do to_windows_text "$DIR/$f"; done
	find "$DIR" -exec touch -h -d "@$SOURCE_DATE_EPOCH" {} +
	( cd "$STAGE" && find "$NAME" -print | LC_ALL=C sort | zip -X -q -9 "$OUT/$NAME.zip" -@ )

	# Linux
	SO="$ROOT/dist/$TAG/linux/inputlock.so"
	[ -f "$SO" ] || { echo "Fehlt: $SO" >&2; exit 1; }
	NAME="inputlock-$ADDON_VERSION-veyon-$VEYON-linux-x86_64"
	DIR="$STAGE/$NAME"
	mkdir -p "$DIR"
	install -m 0644 "$SO" "$DIR/inputlock.so"
	render "$ROOT/packaging/INSTALL-linux.txt.in" "$VEYON" "$DIR/INSTALLATION.txt"
	install -m 0644 "$ROOT/LICENSE" "$ROOT/DISCLAIMER.md" "$ROOT/THIRD-PARTY-NOTICES.md" "$DIR/"
	tar --sort=name --mtime="@$SOURCE_DATE_EPOCH" --owner=0 --group=0 --numeric-owner \
		-C "$STAGE" -cf - "$NAME" | gzip -9 -n > "$OUT/$NAME.tar.gz"

	# einzelne Plugin-Dateien für die Prüfsummenliste
	mkdir -p "$STAGE/sums/veyon-$VEYON"
	cp "$DLL" "$SO" "$STAGE/sums/veyon-$VEYON/"
done

(
	cd "$OUT"
	sha256sum -- *.zip *.tar.gz
	cd "$STAGE/sums"
	sha256sum -- */inputlock.dll */inputlock.so
) > "$OUT/SHA256SUMS.txt"

rm -rf "$STAGE"
ls -l "$OUT"
