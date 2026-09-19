# Hinweise zu Drittkomponenten

## Veyon

Teile des Quellcodes (Aufbau von `InputLockFeaturePlugin`, Sperrlogik in `InputLockWidget`) basieren auf
`plugins/screenlock/ScreenLockFeaturePlugin.cpp` und `core/src/LockWidget.cpp` aus Veyon.

* Copyright © 2017–2026 Tobias Junghans <tobydox@veyon.io>
* Lizenz: GNU General Public License v2 oder später
* Quelle: <https://github.com/veyon/veyon>

Das Plugin wird zur Laufzeit gegen `veyon-core` gelinkt.
Das ist nicht Teil der Release-Dateien, sondern Teil der installierten Veyon-Software.

## Qt

Das Plugin nutzt die Qt-Bibliotheken (Qt Core, Qt Gui, Qt Widgets) von The Qt Company Ltd. und anderen.
Sie sind **nicht** in den Release-Dateien enthalten. Veyon bringt sie mit.
Lizenz: GNU LGPL v3 / GPL v2 / GPL v3. Quelle: <https://www.qt.io>, <https://code.qt.io>

## GCC-Laufzeitbibliotheken (nur Windows-DLL)

Die Windows-DLL enthält statisch gelinkte Teile von `libstdc++`, `libgcc` und `libssp` aus der GNU Compiler Collection.
Diese stehen unter der GPL v3 mit **GCC Runtime Library Exception 3.1**.
Die Ausnahme erlaubt ausdrücklich, sie in Programme unter beliebiger Lizenz einzubinden.
Quelle: <https://gcc.gnu.org>

`libwinpthread-1.dll` (MinGW-w64, MIT/BSD-artige Lizenz) wird dynamisch aus der Veyon-Installation geladen.

## Symbol

`input-lock.png` wurde für dieses Projekt neu erstellt und steht unter derselben Lizenz wie das Projekt (GPL-2.0-or-later).
