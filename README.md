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

| Plattform                     | Datei           | Gebaut für                              |
|-------------------------------|-----------------|-----------------------------------------|
| Windows 10/11, 64 Bit         | `inputlock.dll` | Veyon 4.11.0 bis 4.11.6 (x64)           |
| Linux x86_64 (Ubuntu 24.04)   | `inputlock.so`  | Veyon 4.11.0 bis 4.11.6, Qt 6           |

**Für jede Veyon-Version gibt es ein eigenes Paket**, z. B. `inputlock-1.2.0-veyon-4.11.6-windows-x64.zip`.
Ab Veyon 4.11.5 lädt Veyon nur Plugins, die für genau die installierte Version gebaut wurden.
Die installierte Version zeigt `veyon-cli --version` (unter Windows `veyon-wcli --version`).

Andere Veyon-Versionen oder Linux-Distributionen brauchen einen eigenen Build, siehe [docs/BUILD.md](docs/BUILD.md).

## Installation (kurz)

Das Plugin muss auf **dem Lehrerrechner und auf allen Schülerrechnern** installiert werden.

Paket für die installierte Veyon-Version herunterladen. Jedes Paket enthält eine kurze Anleitung (`INSTALLATION.txt`) und die Lizenz (`LICENSE`).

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

## Lizenz für den Lehrer-PC

Ab Version 1.2.0 gibt es eine **Jahreslizenz pro Lehrer-PC**. Sie legt fest, auf wie vielen Geräten gleichzeitig Eingaben gesperrt sein dürfen. **Ohne Lizenz sind es 5 Geräte.**

* Wählt die Lehrkraft mehr Geräte aus, als die Lizenz erlaubt, kommen die ersten in Namensreihenfolge dran. Bereits gesperrte Geräte zählen mit. Veyon Master zeigt dazu einen Hinweis.
* **Freigeben geht immer**, auch ohne Lizenz. Gesperrte Geräte bleiben gesperrt, wenn die Lizenz abläuft.
* Die Lizenz gehört nur auf die **Lehrer-PCs**, die Schülerrechner prüfen nichts. Sie gilt für den Rechner, dessen fest eingebauter Netzwerkadapter (LAN oder WLAN) in der Lizenz steht. USB-, Docking- und VPN-Adapter zählen nicht.
* Anfrage erzeugen und an kontakt@keepaneyeonit.de senden:
  `veyon-cli inputlock license request <datei>` (unter Windows `veyon-wcli`)
* Lizenz installieren (als Administrator bzw. root):
  `veyon-cli inputlock license install <datei.lic>`
  Die Datei landet in `%ProgramData%\Veyon\Lizenzen\` bzw. `/etc/veyon/lizenzen/`.
* Status anzeigen: `veyon-cli inputlock license`
* Eine Lizenz kann mehrere Add-ons enthalten (`inputlock`, `printercontrol`, `keepaneyeonit`). Dieselbe Datei gilt dann für alle.
* Bei `veyon-cli feature start` gilt die Grenze je Aufruf.

Die Lizenzprüfung regelt die Nutzung der ausgelieferten Builds im Rahmen des Vertrags mit der Schule. Die Rechte aus der GPL bleiben unberührt.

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
scripts/                Build-Skripte für Linux und Windows (Cross-Build mit MinGW), Paketierung
packaging/              Vorlagen der Kurzanleitungen in den Release-Paketen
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
