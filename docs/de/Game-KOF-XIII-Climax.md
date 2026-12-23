<!-- translated from docs/Game-KOF-XIII-Climax.md at 733af81 -->

# The King of Fighters XIII Climax

> **Übersetzung vom Stand 2026-12-23.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Game-KOF-XIII-Climax.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

![The King of Fighters XIII Climax, in typex2-recomp](../images/kof13cl.jpg)

| | |
|---|---|
| Board | Type X2 (2012, SNK Playmore) |
| `games/`-ID | `kof13cl` |
| Status | **Spielbar** auf macOS, in der Android-App und in RetroArch auf Android |
| Programmdatei | `game.exe` (Daten in `media.kof`, Schlüssel in `TypeXmulti/`) |
| Getestetes SHA-256 | `410566560f6cd9ceb1c8cb6e6e5d57a0e26c785694c6884e69ca9be51e98fbb5` (`game.exe`); siehe [getestete Programmdateien](Game-Status.md#tested-executables) |
| Auflösungen | 640×480 (das 16:9-Bild zwischen Balken) |

## Steuerung {#controls}

Gleiches Panel wie bei [KOF XII](Game-KOF-XII.md).

## Was nötig war {#what-it-needed}

- **Flags über Aufrufe hinweg.** Die x87-Mathe-Hilfsfunktionen der MSVC-CRT, etwa
  `sin`, liefern Ergebnisse in EFLAGS, die der Aufrufer prüft. Der Recompiler hält
  Flags in lokalen C-Variablen, daher gab `sin()` Unsinn zurück. Das zerstörte die
  Brenntextur und ließ Stage-Elemente aufblitzen. `Lifter::analyze_flag_exports`
  trägt die Flags jetzt aus diesen Hilfsfunktionen heraus.
- **16:9 in 4:3.** Climax setzt eine 1280×720-Szene in einen 640×480-Backbuffer.
  Der Backbuffer wird mit 2× gerendert (`X2_BB_SCALE`), und beide Frontends
  schneiden das 16:9-Band aus, sodass der Bildschirm ein echtes 1280×720-Bild
  bekommt.
- **Natives.** zlib-`inflate_fast` sowie eine nicht optimierte Byte-Füllschleife,
  die das Laden auf Android dominierte.
- **Link-Time-Optimierung.** Das Spiel wurde ohne Optimierung gebaut: Seine heißen
  Pfade rufen einzeilige Getter auf, und jeder Aufruf bedeutete Sichern und Neuladen
  aller Register. ThinLTO inlinet sie über die generierten Dateien hinweg. Auf dem
  Galaxy Tab A11 sanken schwere Stages von 16,5-18 ms pro Frame (etwa 50 fps) auf
  11-13 ms, sodass jede getestete Stage 60 hält.
- **Archiv-Werkzeug.** `tools/kofarc` listet und entpackt `media.kof` und
  entschlüsselt TXAC-Einträge mit dem Schlüssel in `TypeXmulti/txac`.

## Bekannte Probleme {#known-issues}

Keine offenen.
