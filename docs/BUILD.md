# Selbst bauen

Das Plugin wird gegen den Quellcode **genau der Veyon-Version** gebaut, die auf den Rechnern läuft.
Ab Veyon 4.11.5 ist das Pflicht: Veyon prüft beim Laden die Funktion `veyonPluginBuildVersion()` und lehnt Plugins ab,
die für eine andere Version (major.minor.patch) gebaut wurden. Außerdem hat 4.11.5 die Plugin-Schnittstelle geändert.

Die Skripte nehmen standardmäßig `v4.11.3`. Eine andere Version gibst du als Parameter an, z. B. `scripts/build-linux.sh v4.11.6`.
Jede Version bekommt eigene Arbeitsordner (`build-linux/<tag>`, `build-windows/<tag>`) und Ausgabeordner (`dist/<tag>/`).

## Linux

Voraussetzungen sind die Build-Abhängigkeiten von Veyon für deine Distribution.
Du findest sie in `veyon/.ci/linux.<distribution>/Dockerfile`, z. B. für Ubuntu 24.04:

```bash
sudo apt install git cmake ninja-build g++ qt6-base-dev qt6-5compat-dev qt6-l10n-tools qt6-tools-dev \
  qt6-declarative-dev qt6-httpserver-dev qt6-websockets-dev libpipewire-0.3-dev libspa-0.2-dev xorg-dev \
  libfakekey-dev libvncserver-dev libssl-dev libpam0g-dev libproc2-dev libldap2-dev libsasl2-dev \
  libqca-qt6-dev libqca-qt6-plugins libavcodec-dev libavformat-dev libavutil-dev libswscale-dev
scripts/build-linux.sh
```

Das Ergebnis liegt in `dist/<tag>/linux/inputlock.so`.

Alternativ kannst du `src/inputlock` von Hand nach `veyon/plugins/inputlock` kopieren und Veyon ganz normal mit CMake bauen.
Das Plugin wird dann automatisch mitgebaut und mit installiert.

## Windows (Cross-Build unter Linux)

Veyon für Windows wird offiziell mit MinGW-w64 unter Linux gebaut. Dieses Skript macht das auch, braucht dafür aber keinen kompletten Windows-Build von Qt und Veyon:

```bash
sudo apt install git python3 g++-mingw-w64-x86-64-posix binutils-mingw-w64-x86-64 \
                 qt6-base-dev qt6-base-dev-tools libqca-qt6-dev
scripts/build-windows-mingw.sh
```

Das Ergebnis liegt in `dist/<tag>/windows-x64/inputlock.dll`.

So funktioniert das Skript:
1. Es kompiliert gegen die Header von Qt 6.4 (Ubuntu 24.04) und von Veyon.
2. `moc` und `rcc` laufen mit dem Qt-Werkzeug von Linux.
3. `scripts/gen-import-libs.py` erzeugt Import-Bibliotheken für `Qt6Core.dll`, `Qt6Gui.dll`, `Qt6Widgets.dll` und `veyon-core.dll`, und zwar nur aus den Symbolen, die das Plugin wirklich braucht.
4. Die C++-Laufzeit wird statisch gelinkt. ASLR, DEP und Stack-Protector sind aktiv.
5. Ab Veyon 4.11.5 wird `veyonPluginBuildVersion()` aus `cmake/modules/VeyonPluginBuildVersion.cpp.in` von Veyon erzeugt und mitgelinkt, genau wie beim CMake-Build.

Innerhalb von Qt 6 gilt die Binärkompatibilität von Qt, daher läuft die DLL mit dem neueren Qt 6, das Veyon mitliefert.
Wer ganz sichergehen will, baut das Plugin zusammen mit dem vollständigen Veyon-Windows-Build (`veyon/.ci/windows/build.sh`).

## Optionen

| CMake-Option / Define       | Standard | Bedeutung                                                                  |
|-----------------------------|----------|----------------------------------------------------------------------------|
| `INPUTLOCK_SHOW_INDICATOR`  | `ON`     | Zeigt den Hinweis „Maus und Tastatur sind gesperrt“. Bei `OFF` gibt es nur ein unsichtbares 1×1-Fenster. |

Beim Windows-Skript entfernst du dafür die Zeile `-DINPUTLOCK_SHOW_INDICATOR` in `scripts/build-windows-mingw.sh`.

## Release für alle Veyon-Versionen

```bash
for t in v4.11.0 v4.11.1 v4.11.2 v4.11.3 v4.11.4 v4.11.5 v4.11.6; do
	scripts/build-linux.sh "$t"
	scripts/build-windows-mingw.sh "$t"
done
scripts/package-release.sh 1.2.0 v4.11.0 v4.11.1 v4.11.2 v4.11.3 v4.11.4 v4.11.5 v4.11.6
```

Die Archive und `SHA256SUMS.txt` liegen dann in `dist/release-1.2.0/`. Jedes Archiv enthält das Plugin, eine kurze
Installationsanleitung (`INSTALLATION.txt`, Vorlagen in `packaging/`), `LICENSE`, `DISCLAIMER.md` und `THIRD-PARTY-NOTICES.md`.

Hinweis: Das Veyon-Submodul `3rdparty/kldap` liegt auf `invent.kde.org`. Ist der Server nicht erreichbar, hilft der
GitHub-Spiegel von KDE:
`git config --global url."https://github.com/KDE/kldap.git".insteadOf "https://invent.kde.org/pim/kldap.git"`

## Reproduzierbarkeit

Die Release-Dateien wurden mit genau diesen Skripten auf Ubuntu 24.04 erzeugt:
Linux mit GCC 13 und Qt 6.4.2, Windows mit MinGW-w64 GCC 13 (posix).
Die SHA-256-Prüfsummen stehen im jeweiligen Release.
