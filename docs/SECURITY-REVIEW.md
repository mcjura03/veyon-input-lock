# Sicherheitsprüfung (Version 1.1.0)

Stand: 19.09.2026. Geprüft wurden alle Dateien in `src/inputlock` und die Build-Skripte.

## Angriffsfläche

| Eingang | Bewertung |
|---|---|
| Feature-Nachrichten über das Netzwerk (Master → Service) | Kommen nur über die **authentifizierte** Veyon-Verbindung an. Zugriffskontrolle macht Veyon selbst (`FeatureProviderInterface`). Das Plugin wertet nur Feature-UID und Befehl (`StartLock`/`StopLock`) aus. Unbekannte Befehle werden verworfen (`default: return false`). Parameter (`arguments`) werden bewusst ignoriert. |
| Service → Worker (lokal) | Über die interne Veyon-IPC. Der Worker wird von Veyon selbst gestartet. |
| Dateien, Registry, Umgebungsvariablen | Werden nicht gelesen. |
| Eigene Netzwerkverbindungen | Keine. |
| Benutzereingaben im gesperrten Zustand | Werden nicht verarbeitet, nur „geschluckt“ (Grab). |

## Befunde und Maßnahmen

| Nr. | Befund | Schwere | Status |
|---|---|---|---|
| 1 | `QGuiApplication::primaryScreen()` kann ohne angeschlossenen Bildschirm `nullptr` liefern. Das hätte einen Absturz des Workers verursacht. | niedrig (Verfügbarkeit) | **behoben** in 1.1.0 (Nullprüfung) |
| 2 | Die Windows-DLL wurde ohne Stack-Protector bzw. Fortify gebaut. | niedrig (Härtung) | **behoben**: `-fstack-protector-strong`, `_FORTIFY_SOURCE=2`, ASLR (`--dynamicbase`, `--high-entropy-va`), DEP (`--nxcompat`), `-Wall -Wextra -Werror` |
| 3 | Fehlende Urheberangabe für Code, der von Veyon abgeleitet ist | rechtlich | **behoben**: GPL-Header und SPDX-Kennung in allen Dateien |
| 4 | Stürzt der Worker **während** einer Sperre ab, bleiben die Eingabegeräte unter Windows eventuell deaktiviert, bis der Veyon-Dienst neu startet. | mittel (Verfügbarkeit) | **gemindert**: Beim Dienststart werden die Geräte immer freigegeben. Die Veyon-Bildschirmsperre verhält sich genauso. |
| 5 | Sperre und Bildschirmsperre gleichzeitig: Wird eine aufgehoben, gibt sie die Eingabegeräte frei. | niedrig (Funktion) | dokumentiert |
| 6 | Mehrere Lehrkräfte bzw. Master können sich gegenseitig ent- oder versperren. | niedrig | wie bei Veyon üblich; über die Zugriffskontrolle regelbar |
| 7 | Wer den Plugin-Ordner beschreiben kann, kann beliebigen Code als SYSTEM bzw. root ausführen. | Hinweis | Betrifft alle Veyon-Plugins. Ordnerrechte müssen restriktiv sein. Prüfsummen aus dem Release prüfen. |
| 8 | Release-Binärdateien stammen aus einem inoffiziellen Build (Cross-Build). | Hinweis | Build-Skripte liegen bei, damit das Ergebnis nachvollziehbar ist. SHA-256-Prüfsummen im Release. |

## Nicht betroffen

* Keine Speicherverwaltung von Hand außer dem `InputLockWidget`-Zeiger. Er wird genau einmal angelegt (`== nullptr`-Prüfung) und beim Stoppen gelöscht und auf `nullptr` gesetzt. Einen Double-Free gibt es nicht.
* Keine Formatstrings mit Daten aus dem Netzwerk, keine Puffer, keine Shell-Aufrufe.
* Der Lehrerrechner wird nie gesperrt (`removeLocalHostInterfaces()`). Eine Selbstaussperrung ist damit ausgeschlossen.
* `closeEvent` wird ignoriert. Das Hinweisfenster lässt sich nicht per Alt+F4 schließen, nur Veyon selbst beendet es.
