# Sicherheitsrichtlinie

## Unterstützte Versionen

| InputLock | Veyon  | Unterstützt |
|-----------|--------|-------------|
| 1.1.x     | 4.11.x | ✅          |
| 1.0.x     | 4.11.x | ❌ (bitte auf 1.1 aktualisieren) |

## Sicherheitslücke melden

Bitte melde Sicherheitslücken **nicht** als öffentliches Issue.
Nutze stattdessen die Funktion **„Report a vulnerability“** (GitHub Private Vulnerability Reporting) im Tab *Security* dieses Repositorys.

Hilfreich sind:
* betroffene Version von InputLock und Veyon, Betriebssystem,
* Schritte zum Nachstellen,
* mögliche Auswirkungen.

Ich melde mich nach Möglichkeit innerhalb von 14 Tagen.
Dies ist ein privates Freizeitprojekt, daher kann ich keine festen Reaktionszeiten zusagen.

Betrifft die Lücke **Veyon selbst** (z. B. Authentifizierung oder den Interception-Treiber), melde sie bitte direkt an das Veyon-Projekt: <https://github.com/veyon/veyon/security>.

## Sicherheitsmodell (kurz)

* Das Plugin nutzt **ausschließlich** die Authentifizierung und Zugriffskontrolle von Veyon. Wer die Funktion auf einem Rechner starten darf, legen die Veyon-Einstellungen fest (Schlüsseldateien bzw. Anmeldung, Zugriffskontrollregeln).
* Es öffnet keine eigenen Netzwerkports und liest keine Dateien oder Registry-Werte.
* Es verarbeitet keine Parameter aus Netzwerknachrichten. Ausgewertet wird nur die Feature-ID und der Befehl „Start“ bzw. „Stop“.
* Das Plugin wird aus dem Veyon-Programmordner geladen. Dieser Ordner darf nur für Administratoren bzw. root beschreibbar sein.

Die Ergebnisse der Code-Prüfung stehen in [docs/SECURITY-REVIEW.md](docs/SECURITY-REVIEW.md).
