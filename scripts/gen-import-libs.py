#!/usr/bin/env python3
# Erzeugt .def-Dateien für die Import-Bibliotheken von Qt6Core/Qt6Gui/Qt6Widgets/veyon-core,
# damit inputlock.dll ohne vollständigen Windows-Build von Qt und Veyon gelinkt werden kann.
# Die Symbole werden aus den offenen (undefinierten) Symbolen der Objektdateien gelesen
# und anhand ihres Klassennamens der richtigen DLL zugeordnet.
#
# Copyright (c) 2026 Julian Rahn [mcjura03]
# SPDX-License-Identifier: GPL-2.0-or-later
#
# Aufruf: gen-import-libs.py <ausgabeordner> <objekt.o> [...]

import re
import subprocess
import sys

PREFIX = "x86_64-w64-mingw32-"

OWN_OR_RUNTIME = re.compile(
    r"InputLock|KeepAnEyeOnItLicense|^std::|__cxxabiv1|^operator (new|delete)|^__cxa_|^__stack_chk|^__chk_fail|"
    r"^(atexit|strcmp|strlen|memcpy|memset|memmove)$|^(GetIfTable2|FreeMibTable)$"
)
VEYON = ("VeyonCore", "FeatureWorkerManager", "ComputerControlInterface", "CommandLineIO", "CommandLinePluginInterface")
QCA = ("QCA::",)
WIDGETS = ("QWidget", "QMessageBox", "QDialog")
GUI = ("QFontMetrics", "QKeySequence", "QGuiApplication", "QFont", "QColor", "QCursor", "QPainter", "QScreen")
CORE = ("QArrayData", "QByteArray", "QMetaObject", "QTextStream", "QtSharedPointer", "QCoreApplication",
        "QUuid", "QDebug", "QTimer", "QObject", "QString", "QVariant", "QMessageLogger",
        "qt_version_tag", "qRegisterResourceData", "qUnregisterResourceData",
        # Lizenzmodul (KeepAnEyeOnItLicense) und veyon-cli-Modul
        "QCalendar", "QChar", "QDataStream", "QDate", "QDir", "QElapsedTimer", "QFile", "QFileInfo", "QIODevice",
        "QJsonArray", "QJsonDocument", "QJsonObject", "QJsonValue", "QJsonValueConstRef", "QMetaType", "QSettings",
        "QSysInfo", "QtPrivate", "operator<<", "operator>>", "qEnvironmentVariable", "qt_QMetaEnum_debugOperator")


def demangle(symbol: str) -> str:
    out = subprocess.run([PREFIX + "c++filt", symbol], capture_output=True, text=True, check=True).stdout.strip()
    return re.sub(r"^(non-virtual thunk to |vtable for |typeinfo for )", "", out)


def main() -> int:
    outdir, objects = sys.argv[1], sys.argv[2:]
    nm = subprocess.run([PREFIX + "nm", "-u", *objects], capture_output=True, text=True, check=True).stdout
    symbols = sorted({line.split()[-1] for line in nm.splitlines() if line.strip() and not line.endswith(":")})

    defs = {"Qt6Core": set(), "Qt6Gui": set(), "Qt6Widgets": set(), "veyon-core": set(), "libqca-qt6": set()}
    unknown = []
    for sym in symbols:
        raw = sym[len("__imp_"):] if sym.startswith("__imp_") else sym
        name = demangle(raw)
        if OWN_OR_RUNTIME.search(name):
            continue
        if name.startswith(VEYON):
            defs["veyon-core"].add(raw)
        elif name.startswith(QCA):
            defs["libqca-qt6"].add(raw)
        elif name.startswith(WIDGETS):
            defs["Qt6Widgets"].add(raw)
        elif name.startswith(GUI):
            defs["Qt6Gui"].add(raw)
        elif name.startswith(CORE):
            defs["Qt6Core"].add(raw)
        else:
            unknown.append(name)

    if unknown:
        print("Nicht zuordenbare Symbole (bitte Listen in gen-import-libs.py ergänzen):", *unknown, sep="\n  ")
        return 1

    for dll, syms in defs.items():
        with open(f"{outdir}/{dll}.def", "w", encoding="ascii") as f:
            f.write(f'LIBRARY "{dll}.dll"\nEXPORTS\n')
            f.writelines(f"    {s}\n" for s in sorted(syms))
        print(f"{dll}: {len(syms)} Symbole")
    return 0


if __name__ == "__main__":
    sys.exit(main())
