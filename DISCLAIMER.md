# Haftungsausschluss und rechtliche Hinweise

*English summary below.*

## 1. Kein offizielles Veyon-Produkt

„InputLock“ ist ein **inoffizielles Open-Source-Projekt** von Julian Rahn [mcjura03].
Es gibt keine Verbindung zu Veyon Solutions oder Tobias Junghans. Das Projekt wird von ihnen weder unterstützt noch geprüft oder empfohlen.
Probleme mit diesem Plugin bitte **nicht** an das Veyon-Projekt melden, sondern hier im Repository über „Issues“.

„Veyon“ ist ein Name bzw. eine Marke von Veyon Solutions. Er wird hier nur verwendet, um zu beschreiben, womit das Plugin kompatibel ist (nominative Nutzung).
Alle anderen genannten Marken (z. B. Windows, Qt, Ubuntu) gehören ihren jeweiligen Inhabern.

## 2. Gewährleistung und Haftung

Für die Software gibt es zwei Wege, die rechtlich verschieden sind:

* **Download aus diesem Repository** (Quellcode und Release-Dateien): unentgeltlich unter der GPL.
  Dafür gelten die folgenden Absätze.
* **Jahreslizenz für Lehrer-PCs** (mehr Geräte als ohne Lizenz): Wer eine Lizenz bezieht, schließt einen Vertrag
  mit Julian Rahn. Gewährleistung und Haftung richten sich dann nach diesem Vertrag bzw. den Lizenzbedingungen und
  dem Gesetz. Der Ausschluss in diesem Abschnitt gilt für den Lizenzvertrag nicht.

Beim unentgeltlichen Download wird die Software **„wie sie ist“** zur Verfügung gestellt, **ohne jede Gewährleistung**.
Das gilt ausdrücklich oder stillschweigend, auch für Marktreife, Eignung für einen bestimmten Zweck und Fehlerfreiheit.
Es gelten die Abschnitte 11 und 12 der [GNU General Public License v2](LICENSE).

Soweit gesetzlich zulässig, übernimmt der Autor keine Haftung für Schäden, die durch die Nutzung oder Nichtnutzung dieser Software entstehen.
Dazu gehören insbesondere:
* Datenverlust,
* gesperrte oder nicht mehr bedienbare Rechner,
* Unterrichtsausfall,
* Konflikte mit anderer Software oder mit künftigen Veyon-Versionen.

Unberührt bleibt die Haftung bei Vorsatz und grober Fahrlässigkeit, bei der Verletzung von Leben, Körper oder Gesundheit sowie nach dem Produkthaftungsgesetz, soweit diese gesetzlich nicht ausgeschlossen werden kann.
Für die unentgeltliche Überlassung gelten zudem die gesetzlichen Haftungsprivilegien des Schenkungsrechts (§§ 521, 524 BGB).

## 3. Eingeschränkt getestet

Die Release-Dateien wurden **nicht mit dem offiziellen Veyon-Build-System** erzeugt. Die Windows-DLL ist ein Cross-Build, siehe [docs/BUILD.md](docs/BUILD.md).
Teste das Plugin **vor dem Einsatz im Unterricht** auf einzelnen Rechnern.
Halte immer einen Weg bereit, einen Rechner wieder freizugeben: „Eingaben freigeben“, den Veyon-Dienst neu starten oder den Rechner neu starten.

## 4. Verantwortungsvoller und rechtmäßiger Einsatz

Das Plugin ist für den Einsatz in **eigenen bzw. verwalteten Computerräumen** gedacht, etwa in Schulen, Hochschulen oder Schulungsräumen.
Es darf dort nur im Rahmen der geltenden Regeln eingesetzt werden, zum Beispiel:
* Nutzungsordnung der Einrichtung,
* Schulgesetz des jeweiligen Landes,
* Vorgaben des Schulträgers,
* Mitbestimmung (z. B. Personalrat).

Setze das Plugin **nicht** auf Rechnern ein, für die du keine Berechtigung hast.
Informiere die Nutzerinnen und Nutzer in geeigneter Form darüber, dass ihre Eingabegeräte zentral gesperrt werden können.

## 5. Datenschutz

Das Plugin selbst **speichert und überträgt keine personenbezogenen Daten**.
Es baut keine eigenen Netzwerkverbindungen auf und nutzt ausschließlich die bestehende, authentifizierte Verbindung zwischen Veyon Master und Veyon Service.
Für den datenschutzkonformen Betrieb von Veyon insgesamt ist die jeweilige Einrichtung verantwortlich (DSGVO, Landesdatenschutzgesetze).

## 6. Lizenz

Copyright © 2026 Julian Rahn [mcjura03].
Teile des Codes basieren auf Veyon, Copyright © 2017–2026 Tobias Junghans.
Die Lizenz ist die GNU General Public License, Version 2 oder später (GPL-2.0-or-later).
Die Lizenzprüfung (Jahreslizenz pro Lehrer-PC) regelt die Nutzung der offiziellen Builds im Rahmen des Vertrags
mit der Schule bzw. dem Schulträger. Die Rechte aus der GPL schränkt sie nicht ein.
Hinweise zu Drittkomponenten stehen in [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md).

*Hinweis: Dieser Text ist keine Rechtsberatung. Bei Fragen zum Einsatz in deiner Einrichtung wende dich an deinen Datenschutzbeauftragten bzw. deine Rechtsabteilung.*

---

## English summary

InputLock is an **unofficial** open-source plugin for Veyon by Julian Rahn [mcjura03]. It is **not affiliated with or endorsed by Veyon Solutions**.
The free download from this repository is provided **"as is", without warranty of any kind**, under the GNU GPL
v2 or later. If you obtain an annual license for teacher PCs, warranty and liability are governed by that license
agreement and applicable law instead.
To the extent permitted by law, the author is not liable for any damage resulting from its use.
Test it before production use, and only use it on computers you are authorized to manage.
The plugin itself does not collect or transmit personal data.
