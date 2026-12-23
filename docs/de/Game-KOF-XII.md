<!-- translated from docs/Game-KOF-XII.md at 733af81 -->

# The King of Fighters XII

> **Übersetzung vom Stand 2026-12-23.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Game-KOF-XII.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

![The King of Fighters XII, in typex2-recomp](../images/kof12.jpg)

| | |
|---|---|
| Board | Type X2 (2009, SNK Playmore) |
| `games/`-ID | `kof12` |
| Status | **Spielbar** auf macOS, in der Android-App und in RetroArch auf Android |
| Programmdatei | `game.exe` (Daten in `gamediskimg.arc`, `media/`) |
| Getestetes SHA-256 | `507e057466fd517da90dd19e0fd741d6b630656a352e62570603127f1c8ef395` (`game.exe`); siehe [getestete Programmdateien](Game-Status.md#tested-executables) |
| Auflösungen | 1280×720 (HD); 640×480 (SD: das 16:9-Bild zwischen Balken) |

## Steuerung {#controls}

Vier Tasten, A B C D. Am Automaten liegen sie auf SHOT1 (A), SHOT4 (B),
SHOT2 (C) und SHOT5 (D), nicht auf SHOT1-4, wie der I/O-Test von KOF XII zeigt.
Das Standard-Pad ist die Neo-Geo-"Modern"-Belegung von FinalBurn Neo, sodass
FBNeo-Remaps aus RetroArch unverändert funktionieren. Siehe [Steuerung](Controls.md).

## Was nötig war {#what-it-needed}

Das erste Spiel des Projekts, daher begann der größte Teil der Runtime hier:
- Win32, D3D9, DirectSound, das JVS-Board auf COM2 und der GL-Renderer.
- Die "JVS Libraly 1.06" in diesem Spiel schickt zu Beginn jeder Abfrage `01 02`
  an Knoten 0 und wartet auf eine Antwort (`jvs.c`).
- `inflate_fast` aus zlib 1.2.3 ist durch eine native Routine ersetzt
  (Ladegeschwindigkeit auf Android).
- `tools/arc` entpackt `gamediskimg.arc` zur Untersuchung; das Spiel liest das
  Archiv selbst.

## Bekannte Probleme {#known-issues}

Keine offenen.
