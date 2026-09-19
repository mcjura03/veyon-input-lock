# InputLock: „Eingaben sperren“ für Veyon

Ein inoffizielles Add-on (Plugin) für [Veyon](https://veyon.io), die freie Software zur Steuerung von Computerräumen.

Das Plugin fügt Veyon Master den Button **„Eingaben sperren“ / „Eingaben freigeben“** hinzu.
Damit werden **Tastatur und Maus** der ausgewählten Schülerrechner gesperrt, ähnlich wie bei der eingebauten Bildschirmsperre.
Anders als bei der Bildschirmsperre gilt aber:

* Der Bildschirm wird **nicht abgedunkelt** und bleibt **live** sichtbar. Videos, Präsentationen und Animationen laufen weiter.
* **Desktop, Taskleiste und Startmenü bleiben sichtbar.**
* Oben auf dem Bildschirm erscheint nur ein kleiner Hinweis „Maus und Tastatur sind gesperrt“.

> ⚠️ Dies ist **kein offizielles Veyon-Projekt**. Es gibt keine Verbindung zu Veyon Solutions und keine Unterstützung durch Veyon Solutions.
> Bitte lies vor dem Einsatz den [Haftungsausschluss](DISCLAIMER.md).

---

## Kompatibilität

| Plattform                     | Datei           | Getestet mit / gebaut für   |
|-------------------------------|-----------------|-----------------------------|
| Windows 10/11, 64 Bit         | `inputlock.dll` | Veyon 4.11.3 (x64)          |
| Linux x86_64 (Ubuntu 24.04)   | `inputlock.so`  | Veyon 4.11.3, Qt 6          |

Andere Veyon-Versionen (z. B. 4.12 oder 5.x) oder andere Linux-Distributionen brauchen eventuell einen eigenen Build, siehe [docs/BUILD.md](docs/BUILD.md).

## Installation (kurz)

Das Plugin muss auf **dem Lehrerrechner und auf allen Schülerrechnern** installiert werden.

**Windows:**
1. Veyon-Dienst stoppen.
2. `inputlock.dll` nach `C:\Program Files\Veyon\plugins\` kopieren.
3. Veyon-Dienst starten.

**Linux:**
1. `inputlock.so` in den Veyon-Plugin-Ordner kopieren, z. B. `/usr/lib/x86_64-linux-gnu/veyon/`.
2. `sudo systemctl restart veyon`

Die ausführliche Anleitung mit Prüfsummen, Verteilung auf viele Rechner und Fehlersuche steht in **[docs/INSTALLATION.md](docs/INSTALLATION.md)**.
Einen Installer gibt es bewusst nicht.

## Benutzung

* In Veyon Master Rechner auswählen und **„Eingaben sperren“** klicken. Zum Aufheben auf **„Eingaben freigeben“** klicken.
* Die Funktion ist auch im Rechtsklick-Menü eines Rechners.
* Per Kommandozeile:
  `veyon-cli feature start <host> InputLock` bzw. `veyon-cli feature stop <host> InputLock`
  (unter Windows `veyon-wcli`).

## Wie funktioniert das?

Das Plugin nutzt dieselben Plattformfunktionen von Veyon wie die eingebaute Bildschirmsperre, lässt aber das Vollbildfenster weg:

| Plattform     | Tastatur                                   | Maus                                      |
|---------------|--------------------------------------------|-------------------------------------------|
| Windows       | Interception-Treiber von Veyon             | Interception-Treiber von Veyon            |
| Linux / X11   | leere Tastaturbelegung + X11-Keyboard-Grab | X11-Pointer-Grab                          |
| Linux/Wayland | Input-Block-Helper von Veyon               | Input-Block-Helper von Veyon              |

Details zum Code stehen in [docs/SECURITY-REVIEW.md](docs/SECURITY-REVIEW.md).

## Projektstruktur

```
src/inputlock/          Quellcode des Plugins (wird in veyon/plugins/ eingebunden)
scripts/                Build-Skripte für Linux und Windows (Cross-Build mit MinGW)
docs/                   Installation, Build, Sicherheitsprüfung
LICENSE                 GNU GPL v2
DISCLAIMER.md           Haftungsausschluss und rechtliche Hinweise
SECURITY.md             Sicherheitslücken melden
THIRD-PARTY-NOTICES.md  Hinweise zu Drittkomponenten
CHANGELOG.md            Änderungen
```

## Lizenz

Copyright © 2026 Julian Rahn [mcjura03]

Teile des Codes basieren auf `ScreenLockFeaturePlugin` und `LockWidget` aus Veyon,
Copyright © 2017–2026 Tobias Junghans.

Dieses Programm ist freie Software. Du kannst es unter den Bedingungen der **GNU General Public License, Version 2 oder (nach deiner Wahl) jeder späteren Version** weitergeben und/oder verändern.
Den vollständigen Lizenztext findest du in [LICENSE](LICENSE).

„Veyon“ ist ein Name bzw. eine Marke von Veyon Solutions. Er wird hier nur verwendet, um die Kompatibilität zu beschreiben.
