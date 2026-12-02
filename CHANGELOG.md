# Changelog

Das Format orientiert sich an [Keep a Changelog](https://keepachangelog.com/de/1.1.0/). Die Versionen folgen [Semantic Versioning](https://semver.org/lang/de/).

## [1.2.0] – 2026-12-02

### Hinzugefügt
- Jahreslizenz pro Lehrer-PC: Eingaben werden auf höchstens so vielen Geräten gleichzeitig gesperrt, wie die Lizenz erlaubt
  (ohne Lizenz 5). Werden mehr ausgewählt, kommen die ersten in Namensreihenfolge dran; Veyon Master zeigt einen Hinweis.
  Freigeben ist nie eingeschränkt.
- Lizenzdatei `*.lic` (signiert, an die dauerhafte MAC eines fest eingebauten Adapters gebunden) in
  `%ProgramData%\Veyon\Lizenzen` bzw. `/etc/veyon/lizenzen`.
- Kommandozeile: `veyon-cli inputlock license`, `license request [datei]`, `license install <datei>`.
- Lizenzmodul identisch mit KeepAnEyeOnIT und PrinterControl (`KeepAnEyeOnItLicense.*`). Builds ohne öffentlichen
  Schlüssel in `KeepAnEyeOnItLicenseKeys.h` begrenzen nichts.
- Lizenzschlüssel `k1` ist eingetragen, die Prüfung ist aktiv: Lehrer-PCs ohne Lizenz sperren höchstens 5 Geräte gleichzeitig.

### Geändert
- Windows-Build: zusätzlich `libqca-qt6.dll` (aus Veyon) und `iphlpapi`.
- Releases gibt es jetzt **pro Veyon-Version** (4.11.0 bis 4.11.6), jeweils für Windows x64 und Linux x86_64.
  Jedes Paket enthält eine kurze Anleitung zur Installation per Kopieren (`INSTALLATION.txt`) und die Lizenz.
- Windows-Build exportiert `veyonPluginBuildVersion()` wie `build_veyon_plugin()` ab Veyon 4.11.5. Ohne diese
  Funktion lädt Veyon ab 4.11.5 das Plugin nicht. Plugins aus 1.1.0 laufen daher nicht mit Veyon 4.11.5 und 4.11.6.
- Build-Skripte verwenden pro Veyon-Version eigene Arbeits- und Ausgabeordner (`dist/<tag>/…`). Bisher wurde beim
  zweiten Aufruf mit anderer Version der zuerst geklonte Veyon-Quellcode wiederverwendet.
- Neu: `scripts/package-release.sh` schnürt die Release-Archive und `SHA256SUMS.txt` (reproduzierbare Zeitstempel).
- Build-Skripte im Repository wieder ausführbar.

### Behoben
- README: doppelte Produktkennung in der Lizenzbeschreibung.

## [1.1.0] – 2026-09-19

### Geändert
- Desktop, Taskleiste und Startmenü werden beim Sperren **nicht mehr ausgeblendet**. Die Veyon-Einstellungen dafür gelten nur noch für die normale Bildschirmsperre.
- Herausgeber ist jetzt Julian Rahn [mcjura03].
- Releases enthalten nur noch die Plugin-Dateien für die Installation von Hand. Einen Installer gibt es nicht mehr.

### Sicherheit
- Nullprüfung für `QGuiApplication::primaryScreen()`: kein Absturz des Workers ohne Bildschirm.
- Windows-DLL gehärtet: Stack-Protector, `_FORTIFY_SOURCE=2`, ASLR, DEP.
- GPL-Lizenzkopf und Urheberangaben für den von Veyon abgeleiteten Code ergänzt.

### Hinzugefügt
- Linux-Build (`inputlock.so`, Ubuntu 24.04 / Veyon 4.11.3).
- Build-Skripte, Dokumentation, Haftungsausschluss, Sicherheitsrichtlinie.

## [1.0.0] – 2026-09-19

### Hinzugefügt
- Erste Version: Funktion „Eingaben sperren“ für Veyon 4.11 (Windows x64).
