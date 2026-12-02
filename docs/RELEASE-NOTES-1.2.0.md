## InputLock 1.2.0: „Eingaben sperren“ für Veyon 4.11.0 bis 4.11.6

Sperrt Tastatur und Maus der Schülerrechner. Der Bildschirm wird dabei **nicht** abgedunkelt, und Desktop sowie Taskleiste bleiben sichtbar.

**Inoffizielles Plugin, nicht mit Veyon Solutions verbunden.** Bitte vorher den Haftungsausschluss (`DISCLAIMER.md`, liegt jedem Paket bei) lesen.

### Welches Paket?

Es gibt **ein Paket pro Veyon-Version und Plattform**. Ab Veyon 4.11.5 lädt Veyon nur Plugins, die für genau die installierte Version gebaut wurden.
Die installierte Version zeigt `veyon-cli --version` (Windows: `"C:\Program Files\Veyon\veyon-wcli.exe" --version`).

| Veyon | Windows 10/11 x64 | Linux x86_64 (Ubuntu 24.04, Qt 6) |
|---|---|---|
| 4.11.6 | `inputlock-1.2.0-veyon-4.11.6-windows-x64.zip` | `inputlock-1.2.0-veyon-4.11.6-linux-x86_64.tar.gz` |
| 4.11.5 | `inputlock-1.2.0-veyon-4.11.5-windows-x64.zip` | `inputlock-1.2.0-veyon-4.11.5-linux-x86_64.tar.gz` |
| 4.11.4 | `inputlock-1.2.0-veyon-4.11.4-windows-x64.zip` | `inputlock-1.2.0-veyon-4.11.4-linux-x86_64.tar.gz` |
| 4.11.3 | `inputlock-1.2.0-veyon-4.11.3-windows-x64.zip` | `inputlock-1.2.0-veyon-4.11.3-linux-x86_64.tar.gz` |
| 4.11.2 | `inputlock-1.2.0-veyon-4.11.2-windows-x64.zip` | `inputlock-1.2.0-veyon-4.11.2-linux-x86_64.tar.gz` |
| 4.11.1 | `inputlock-1.2.0-veyon-4.11.1-windows-x64.zip` | `inputlock-1.2.0-veyon-4.11.1-linux-x86_64.tar.gz` |
| 4.11.0 | `inputlock-1.2.0-veyon-4.11.0-windows-x64.zip` | `inputlock-1.2.0-veyon-4.11.0-linux-x86_64.tar.gz` |

`SHA256SUMS.txt` enthält die Prüfsummen aller Archive und der einzelnen Plugin-Dateien.

### Installation per Kopieren

Jedes Paket enthält eine kurze Anleitung (`INSTALLATION.txt`) und die Lizenz (`LICENSE`). Kurz gesagt:
Datei in den Veyon-Plugin-Ordner kopieren und den Veyon-Dienst neu starten, auf dem Lehrerrechner **und** auf allen Schülerrechnern.
Es gibt keinen Installer. Ausführlich: `docs/INSTALLATION.md` im Repository.

### Änderungen
- Neu: Jahreslizenz pro Lehrer-PC. Ohne Lizenz lassen sich 5 Geräte gleichzeitig sperren, Freigeben geht immer.
  Die Lizenzdatei (`*.lic`) wird nur auf Lehrer-PCs nach `%ProgramData%\Veyon\Lizenzen\` bzw. `/etc/veyon/lizenzen/` kopiert.
- Builds für alle Veyon-Versionen 4.11.0 bis 4.11.6.
- Kompatibel mit der Plugin-Versionsprüfung von Veyon 4.11.5 und neuer. **Die Dateien aus 1.1.0 laufen nicht mit Veyon 4.11.5 und 4.11.6.**
- Nach jedem Veyon-Update (auch Patch-Versionen) das Paket für die neue Version installieren.
