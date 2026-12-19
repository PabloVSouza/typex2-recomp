<!-- translated from docs/Porting-a-Game.md at 4f5b983 -->

# Ein Spiel portieren

> **Übersetzung vom Stand 2026-12-18.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Porting-a-Game.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

Hier steht Schritt für Schritt, was die Portierung der sechs unterstützten
Spiele erfordert hat. Behalten Sie die [Projektregeln](../../CLAUDE.md) im Blick:
nur die Sprachen des Projekts (C, Rust, TypeScript, Shell), nichts urheberrechtlich Geschütztes in git und niemals in den
Ordner des Spiels schreiben.

## 1. Rekompilieren {#1-recompile}

```sh
cmake --build build --target x2recomp
build/recompiler/x2recomp "<game dir>/game.exe" games/<id>/gen
```

- **Prüfen Sie `report.txt`.** Dort stehen nicht unterstützte Instruktionen.
  `outsb` / `insd` / `aas` stammen von Daten, die fälschlich als Code gelesen
  wurden, und sind harmlos.
- **Leiten Sie `x2recomp` nicht in `head` um.** SIGPIPE bricht es mittendrin
  ab, und `funcs.h` und `table.c` passen dann nicht mehr zusammen.

## 2. Bauen {#2-build}

1. Fügen Sie das Label des Spiels in die `if(game STREQUAL ...)`-Kette von
   `runtime/CMakeLists.txt` ein.
2. Konfigurieren und bauen:

```sh
cmake -S . -B build && cmake --build build --target x2-<id>
```

## 3. Headless ausführen und Imports ergänzen {#3-run-headless-and-fill-in-imports}

```sh
cd "<game dir>"
SDL_AUDIO_DRIVER=dummy X2_NOPRESENT=1 X2_SHOT=300,600 X2_SHOT_PATH=$TMPDIR/s.png \
    /path/to/build/x2-<id> . -vv
```

- **Fehlende Imports.** `-vv` listet sie auf („unimplemented import DLL!Name“).
  Der erste Aufruf eines solchen Imports hält das Spiel an und nennt den
  Aufrufer. Implementieren Sie ihn in der passenden Tabelle in
  `runtime/src/hle/*.c`.
- **Neue DLL-Versionen.** Eine neue Version einer DLL (`d3dx9_31.dll`, ...) ist
  ein Alias in `hle_modules[]` (`loader.c`) und in `fake_modules[]`
  (`hle/k32_misc.c`).
- **Folgen Sie dem Code des Spiels.** Bevor Sie ein Protokoll erraten, lesen
  Sie, was das Spiel tut. Die Disassembly von `game.exe` und der generierte
  C-Code nebeneinander beantworten die meisten Fragen.

## 4. Eingaben {#4-inputs}

- **Tastenbelegung finden.** Öffnen Sie den INPUT TEST im Testmenü des Spiels.
  `X2_INPUT=900:t,910:-,...` steuert den Testschalter und die Tasten per Skript.
- **Wenn das I/O-Board nie erscheint**, sehen Sie nach, wie das Spiel es
  öffnet. BlazBlue CT spricht vor JVS mit einem I/O-Board-Controller, und sein
  I/O-Thread suspendiert sich jeden Frame selbst.
- **Fügen Sie eine Standard-Gamepad-Belegung** in `padmap.c` hinzu, wenn das
  Panel nicht KOF-artig ist. Dokumentieren Sie die `X2_PAD`-Zeile für
  8-Tasten-Sticks.

## 5. Android {#5-android}

1. Fügen Sie das Spiel zu `X2_GAMES` hinzu und bauen Sie den Core:
   `cmake --build build-android --target typex2_libretro`. Ein einfaches
   `cmake --build build-android` baut den Core **nicht** neu.
2. Kopieren Sie das Spiel nach `ROMs/arcade/<Game>.x2/`.
3. Messen Sie mit `X2_PACELOG` und `X2_PROF`. Siehe
   [Android und RetroArch](Android-and-RetroArch.md).

## 6. Regressionsprüfung und Dokumentation {#6-regression-check-and-docs}

- **Änderungen am Recompiler.** Generieren Sie nach jeder Änderung am
  Recompiler das `gen/` jedes Spiels neu.
- **Die anderen Spiele prüfen.** Mindestens ihren Attract-Modus. Verwenden Sie
  pixelgleiche Screenshots eines deterministischen Bildschirms (Titel,
  Charakterauswahl), wenn eine Änderung die Ausgabe nicht verändern soll.
- **Die Dokumentation aktualisieren:**
  - die Seite des Spiels und den [Spielstatus](Game-Status.md);
  - die Spieletabelle im README und [Debugging](Debugging.md#switches) für neue Switches;
  - `CLAUDE.md` (Spieletabelle).
- **Committen und pushen.**
