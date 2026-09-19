## InputLock 1.1.0: „Eingaben sperren“ für Veyon 4.11

Sperrt Tastatur und Maus der Schülerrechner. Der Bildschirm wird dabei **nicht** abgedunkelt, und Desktop sowie Taskleiste bleiben sichtbar.

**Inoffizielles Plugin, nicht mit Veyon Solutions verbunden.** Bitte vorher den [Haftungsausschluss](../DISCLAIMER.md) lesen.

### Downloads

| Datei | Plattform |
|---|---|
| `inputlock-1.1.0-windows-x64.zip` | Windows 10/11 x64, Veyon 4.11.3 |
| `inputlock-1.1.0-linux-x86_64.tar.gz` | Linux x86_64 (Ubuntu 24.04), Veyon 4.11.3 |
| `SHA256SUMS.txt` | Prüfsummen |

Es gibt keinen Installer. Die Installation von Hand beschreibt [docs/INSTALLATION.md](INSTALLATION.md).
Kurz gesagt: Datei in den Veyon-Plugin-Ordner kopieren und den Veyon-Dienst neu starten, auf dem Lehrerrechner **und** auf allen Schülerrechnern.

### Änderungen
- Desktop, Taskleiste und Startmenü bleiben während der Sperre sichtbar.
- Sicherheit: Nullprüfung für den Bildschirm, gehärteter Windows-Build (Stack-Protector, ASLR, DEP).
- Neu: Linux-Build.
