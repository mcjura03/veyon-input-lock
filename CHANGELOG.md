# Changelog

Das Format orientiert sich an [Keep a Changelog](https://keepachangelog.com/de/1.1.0/). Die Versionen folgen [Semantic Versioning](https://semver.org/lang/de/).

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
