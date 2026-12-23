<!-- translated from docs/Game-Chaos-Breaker.md at 733af81 -->

# Chaos Breaker

> **Übersetzung vom Stand 2026-12-23.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Game-Chaos-Breaker.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

![Chaos Breaker, in typex2-recomp](../images/chaosbreaker.jpg)

| | |
|---|---|
| Board | Type X (Taito, 2004; dieser Build: Version 2.02A, 2004/12/07) |
| `games/`-ID | `chaosbreaker` |
| Status | **Spielbar** auf macOS und in der Android-App: Attract-Modus, Münze / Start, How to Play, Charakter- und Reihenfolgeauswahl, Kämpfe, das Testmenü. Kämpfe laufen auf dem Test-Tablet mit 60 fps (etwa 2,5 ms Spielarbeit pro Frame); RetroArch noch nicht getestet. |
| Programmdatei | `game.exe` (die `dinput8.dll` und `Detoured.dll` mancher Dumps werden ignoriert) |
| Getestetes SHA-256 | `2bd0d01ebb77d3145e42df401dc10952ac5ffc389f9a97574d3a7301471f3b8f` (`game.exe`); siehe [getestete Programmdateien](Game-Status.md#tested-executables) |
| Auflösungen | 640×480 |

## Steuerung {#controls}

Vier Tasten, A B C D (schwacher, mittlerer und starker Angriff, Blow), auf den
Automatentasten SHOT1-4 in einer Reihe: dasselbe Panel wie bei BlazBlue, daher
bekommen Pads die Belegung von BlazBlue und `X2_PAD` verwendet die Tastennummern
1-4. Helfer-Angriffe sind A+B und B+C, Items C+D. Das Testmenü öffnet sich mit
dem Testschalter (F2, oder Select gedrückt halten).
[Steuerung](Controls.md).

## Was nötig war {#what-it-needed}

Sehr wenig: das erste Spiel aus Taitos eigener Engine und das älteste hier.

- **Direct3D 8**, wie bei KOF Maximum Impact Regulation A: Die D3D8-Interfaces
  laufen über die von D3D9.
- **JVS auf COM2**: ein I/O-Board vom SEGA-Typ, wie bei den anderen Type-X-Spielen.
- **Zwei Win32-Aufrufe:** `SystemParametersInfoA` (der Arbeitsbereich des
  Desktops) und `SearchPathA` (um die eigenen Dateien zu finden).
- **DirectMusic für die Musik.** Die Hintergrundmusik besteht aus 38 MIDI-Dateien
  (`sound/midi`), abgespielt über Performance, Loader und Segmente von
  DirectMusic; Windows synthetisiert sie mit seinem GS-Soundset (`gm.dls`), das
  nicht weitergegeben werden darf. `hle/dmusic.c` spielt sie mit TinySoundFont
  und GeneralUser GS, einem freien General-MIDI-SoundFont, der in den Build des
  Spiels eingebettet ist (32 MB), daher klingen die Instrumente ähnlich wie am
  Automaten, aber nicht gleich. Das Spiel baut DirectMusic bei jedem Titelwechsel
  neu auf, setzt eine Master-Lautstärke und blendet sie aus. Bis das hinzukam,
  hatte das Spiel überhaupt keine Musik.
