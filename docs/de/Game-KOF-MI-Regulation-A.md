<!-- translated from docs/Game-KOF-MI-Regulation-A.md at 733af81 -->

# The King of Fighters: Maximum Impact Regulation A

> **Übersetzung vom Stand 2026-12-23.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Game-KOF-MI-Regulation-A.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

![The King of Fighters: Maximum Impact Regulation A, in typex2-recomp](../images/kofmira.jpg)

| | |
|---|---|
| Board | Type X2 (2007, SNK Playmore) |
| `games/`-ID | `kofmira` |
| Status | **Spielbar** auf macOS und in der Android-App: Introfilm, Attract-Demo, Testmenü, Charakterauswahl und Kämpfe. In RetroArch Kämpfe (geskriptet: drei Charaktere, Farben und Reihenfolge) mit 60 fps. |
| Programmdatei | `game.exe` (PE32, 28-MB-Image; RenderWare-Engine; Daten in `data/`, `diskimg/`) |
| Getestetes SHA-256 | `cc40c926e19f17dd373c87a3d83120cb6c22c2f3ca9b492e28a6178813f6256f` (`game.exe`); siehe [getestete Programmdateien](Game-Status.md#tested-executables) |
| Auflösungen | 640×480 |

## Steuerung {#controls}

Gleiches Panel und gleiche Standardbelegung wie bei [KOF XII](Game-KOF-XII.md).
Der INPUT TEST des Spiels bestätigt A B C D auf den Automatentasten SHOT1, SHOT4,
SHOT2 und SHOT5.

**Testmenü.** Hoch und runter wählen aus, links und rechts ändern einen Wert. In
den Unterseiten (in GAME SETTING geprüft) reagieren SAVE&EXIT und EXIT nur auf
**C** (Automatentaste SHOT2), nicht auf A, Start oder den Testschalter: Mit A
passiert nichts. SAVE&EXIT schreibt die Einstellungen nach `OptionData` im
Spielordner, das beim Start wieder gelesen wird.

## Was nötig war {#what-it-needed}

- **Frame-Takt.** Die Hauptschleife (0x40a8b0) kreist auf `timeGetTime` und
  führt jedes Mal einen Frame aus, wenn die vergangenen ms × 60 die 1000
  überschreiten. Gegen die Uhr des Bildschirms liefen dabei ab und zu zwei Frames
  direkt hintereinander: Auf Android kam ein Drittel der Frames in den
  Auswahlbildschirmen und der Szene vor dem Kampf zu spät (12-17 von 120 nach der
  Korrektur). Ein Byte-Patch in `lift.rs` lässt es einen Frame pro Durchlauf
  ausführen.

- **C-Runtime als DLL.** Es bindet `MSVCR80.dll` ein, statt die CRT in der
  Programmdatei mitzubringen. `hle/msvcrt.c` implementiert ihre 93 Importe. Zwei
  davon (`_acmdln`, `_adjust_fdiv`) sind Variablen, die der Loader jetzt als
  Datenimporte bindet.
- **Direct3D 8.** Das Spiel rendert mit D3D8. `hle/d3d9.c` hat eine D3D8-Schicht
  über der D3D9-Implementierung:
  - IDirect3D8 / IDirect3DDevice8 und die D3D8-vtables für Texturen und Surfaces;
  - Vertex-Shader aus D3D8-Deklarations-Tokens (Eingaberegister, gebunden durch
    eingefügte `dcl`-Anweisungen);
  - Sampler-States, gesetzt über Texture Stage States;
  - `SetIndices` mit einem Basis-Vertex, `CopyRects`;
  - tokenbasierte State Blocks.
- **DirectDraw-Overlay-Filme.** Der Introfilm läuft in einer YUY2-Overlay-Surface:
  `hle/ddraw.c` stellt die Surfaces und das Flipping bereit. Das Overlay wird bei
  `Present` über den Frame gezeichnet und verschwindet, wenn das Spiel es freigibt.
- **Recompiler:**
  - Code in einem zweiten Abschnitt (`PSFD00`, die Film-Middleware) wird jetzt
    gefunden;
  - sättigende, mittelnde, Multiply-Add-, Pack- und Wort-Shuffle-Befehle von
    MMX / SSE2, die der Filmdecoder nutzt;
  - 16-Bit-`pushf` / `popf` (eine CPUID-Prüfung).
- **Dateien:** WAV-Lesen mit `mmio*` und laufwerksrelative Pfade
  (`C:data\x.bmp`, das Dateisystem von RenderWare).
- **Speicher:** Surfaces werden bei der Freigabe gelöscht. Das Spiel erzeugt jeden
  Frame eine Bild-Surface.
- **Treffergeräusche:** Das Spiel spielt jeden Sound aus einem Pool duplizierter
  Puffer, immer wieder nur mit `Play`. Ein einmaliger Puffer, der bis zum Ende
  gespielt hat, hat seinen Cursor in DirectSound wieder am Anfang; am Ende
  belassen, spielten über die Hälfte der Treffer eines Kampfs nichts ab
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)). Die
  `mmioOpen`-Fehler im Log sind das Spiel, das eine Datei hinter der letzten
  jedes Sound-Ordners prüft: Es fehlt nichts.

## Bekannte Probleme {#known-issues}

- Android: Introfilm und Attract-Modus laufen auf dem Test-Tablet mit 60 fps (RetroArch und die App, Vulkan und GL). Geskriptete Kämpfe in RetroArch (`X2_INPUT`: Münze, Start, drei Charaktere mit ihren Farben, die Reihenfolge mit A B C) laufen mit 59,5-60,5 fps und 13-17 verspäteten Frames pro 120; die Frames des Spiel-Threads erreichen 15-23 ms, nah am Budget. Der Kampfbeginn lädt in einem Frame von etwa 1 s, und jedes nächste Teammitglied in 0,3-0,5 s: größtenteils das eigene Laden des Spiels.
- Selten wird der weiße Guard-(Block-)Effekt kurz als schwarze Form gezeichnet. Ein
  Spieler sah es unter Windows mit Vulkan und mit OpenGL
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)); in langen
  geskripteten Kämpfen auf macOS nicht nachgestellt, und noch kein Screenshot.
- In der C-Runtime werden `longjmp` und das Verteilen von C++- / SEH-Exceptions
  nicht unterstützt; sie brechen mit einem benannten Fehler ab.
