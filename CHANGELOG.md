# Changelog

Das Format orientiert sich an [Keep a Changelog](https://keepachangelog.com/de/1.1.0/). Die Versionen folgen [Semantic Versioning](https://semver.org/lang/de/).

## [1.2.0] – 2026-11-29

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
