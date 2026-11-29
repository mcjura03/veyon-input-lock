# Installation

Es gibt keinen Installer. Das Plugin ist eine einzelne Datei, die du von Hand in den Plugin-Ordner von Veyon kopierst.

**Wichtig:**
* Installiere das Plugin auf **dem Lehrerrechner (Veyon Master) und auf allen Schülerrechnern (Veyon Service)**.
* Verwende nur die Datei, die zu deiner Plattform und Veyon-Version passt (siehe [README](../README.md#kompatibilität)).
* Für die Installation brauchst du Administrator- bzw. root-Rechte.

---

## 1. Download prüfen (empfohlen)

Lade die Dateien nur von der offiziellen Release-Seite dieses Repositorys herunter.
Vergleiche dann die SHA-256-Prüfsumme mit `SHA256SUMS.txt` aus dem Release.

**Windows (PowerShell):**
```powershell
Get-FileHash .\inputlock.dll -Algorithm SHA256
```

**Linux:**
```bash
sha256sum -c SHA256SUMS.txt --ignore-missing
```

Stimmt die Prüfsumme nicht überein, darfst du die Datei **nicht** verwenden.

---

## 2. Windows (64 Bit)

Öffne eine **Eingabeaufforderung als Administrator**:

```bat
"C:\Program Files\Veyon\veyon-wcli.exe" service stop
copy /Y inputlock.dll "C:\Program Files\Veyon\plugins\"
"C:\Program Files\Veyon\veyon-wcli.exe" service start
```

Danach Veyon Master neu starten, falls er geöffnet ist.

Hast du Veyon in einen anderen Ordner installiert, passe den Pfad an. Der richtige Ordner ist der, in dem `screenlock.dll` liegt.

### Auf viele Rechner verteilen

Verteile die drei Befehle oben z. B. per GPO-Startskript, PDQ Deploy, Intune oder opsi.
Beispiel für ein Skript, das neben `inputlock.dll` liegt (`install-inputlock.cmd`):

```bat
@echo off
set VEYON=%ProgramFiles%\Veyon
if not exist "%VEYON%\veyon-service.exe" exit /b 1
"%VEYON%\veyon-wcli.exe" service stop
copy /Y "%~dp0inputlock.dll" "%VEYON%\plugins\" || exit /b 2
"%VEYON%\veyon-wcli.exe" service start
```

### Nach einem Veyon-Update

Der Veyon-Installer leert beim Update den Ordner `plugins`.
**Nach jedem Veyon-Update musst du `inputlock.dll` erneut kopieren.**
Bei einem Update auf eine neue Hauptversion kann auch ein neuer Build des Plugins nötig sein.

---

## 3. Linux (x86_64)

Die mitgelieferte `inputlock.so` wurde für **Ubuntu 24.04 und Veyon 4.11.3 mit Qt 6** gebaut.
Für andere Distributionen baust du das Plugin am besten selbst, siehe [BUILD.md](BUILD.md).

1. Plugin-Ordner der Installation herausfinden:
   ```bash
   dirname "$(find /usr/lib* -name 'screenlock.so' -path '*veyon*' 2>/dev/null | head -1)"
   ```
   Üblich ist `/usr/lib/x86_64-linux-gnu/veyon`.
2. Datei kopieren und den Dienst neu starten:
   ```bash
   sudo install -m 0644 -o root -g root inputlock.so /usr/lib/x86_64-linux-gnu/veyon/
   sudo systemctl restart veyon
   ```

Die Datei darf nur für root beschreibbar sein (`0644`, Besitzer `root`).

---

## 4. Prüfen, ob es funktioniert

```bash
veyon-cli feature list | grep InputLock        # Linux
"C:\Program Files\Veyon\veyon-wcli.exe" feature list   # Windows
```

In der Liste muss `InputLock` („Eingaben sperren“) stehen.
In Veyon Master erscheint dann der Button **„Eingaben sperren“**.

### Lizenz (nur Lehrer-PCs)

Ohne Lizenz lassen sich 5 Geräte gleichzeitig sperren. Für mehr:

```bash
veyon-cli inputlock license request lizenzanfrage.json    # Anfrage an kontakt@keepaneyeonit.de senden
sudo veyon-cli inputlock license install R204-LEHRER.lic  # Windows: veyon-wcli als Administrator
veyon-cli inputlock license                               # Status
```

Die Lizenzdatei kann auch von Hand oder per Softwareverteilung nach `%ProgramData%\Veyon\Lizenzen\` bzw. `/etc/veyon/lizenzen/` kopiert werden. Veyon Master liest den Ordner einmal pro Minute neu ein.

## 5. Fehlersuche

| Problem | Lösung |
|---|---|
| Button fehlt in Veyon Master | Plugin auch auf dem Lehrerrechner installiert? Veyon Master neu gestartet? Im Veyon Configurator unter **Master → Funktionen** prüfen, ob die Funktion deaktiviert ist. |
| Button da, Sperre wirkt nicht | Plugin auf dem Schülerrechner installiert und Veyon-Dienst neu gestartet? Zugriffskontrollregeln prüfen. |
| `InputLock` fehlt in `feature list` | Falsche Datei für Plattform oder Version, oder falscher Ordner. Im Veyon-Log (Configurator → Protokollierung) nach „inputlock“ suchen. |
| Rechner bleibt gesperrt | Mit „Eingaben freigeben“ entsperren. Wenn das nicht geht: Veyon-Dienst neu starten oder Rechner neu starten. Beim Dienststart werden die Eingabegeräte immer freigegeben. |

## 6. Deinstallation

* **Windows:** Dienst stoppen, `C:\Program Files\Veyon\plugins\inputlock.dll` löschen, Dienst starten.
* **Linux:** `sudo rm /usr/lib/x86_64-linux-gnu/veyon/inputlock.so && sudo systemctl restart veyon`
