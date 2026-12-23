<!-- translated from docs/Game-BlazBlue-CS.md at 733af81 -->

# BlazBlue: Continuum Shift

> **Übersetzung vom Stand 2026-12-23.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Game-BlazBlue-CS.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

![BlazBlue: Continuum Shift, in typex2-recomp](../images/bbcs.jpg)

| | |
|---|---|
| Board | Type X2 (2009, Arc System Works) |
| `games/`-ID | `bbcs` |
| Status | **Spielbar** auf macOS und in RetroArch auf Android: Introfilm, Arcade und Versus mit 60 fps. Die Android-App ist nicht getestet. |
| Programmdatei | `game.exe` (`d3dx9_31.dll`) |
| Getestetes SHA-256 | `52f22a979460431213ba26c1fa6e59f877cb8b21a5cf466a109a2f1ac5a6c74a` (`game.exe`); siehe [getestete Programmdateien](Game-Status.md#tested-executables) |
| Auflösungen | 1280×768 (HD); 640×480 (SD: das 5:3-Bild zwischen Balken) |

## Steuerung {#controls}

Vier Tasten, A B C D, auf den Automatentasten SHOT1-4. Der INPUT DEVICE TEST
nennt sie BUTTON 1-4.

Die Standardbelegung ist die der PS3-Version (Xbox-Namen in Klammern):

| Pad-Tasten | Spieltasten |
|---|---|
| Quadrat (X), Dreieck (Y), Kreis (B) | A B C |
| Kreuz (A) | D |
| R1 | B+C (Wurf) |
| R2 | A+B (Barrier) |
| L1 | A+B+C (Rapid Cancel) |
| L2 | A+B+C+D |

Auf einem 8-Tasten-Stick mit den Reihen L1 Y X R1 / L2 B A R2:

```
X2_PAD=l1=1,west=2,north=3,r1=123,l2=4,south=23,east=12,r2=1234
```

## Was nötig war {#what-it-needed}

- **Kompilierte D3DX-Effekte.**
  - Ein fx_2_0-Parser und eine Preshader-VM (`gfx/fx.c`).
  - `ID3DXEffect`, das das Device über dessen eigene vtable steuert
    (`hle/d3dx_effect.c`).
  - `tools/fxdump` listet jeden in der Programmdatei eingebetteten Effekt auf.
- **Shader.** ps_1_x-Bytecode wird vor der Übersetzung in ps_2_0 umgeschrieben,
  mit Result-Shift-Modifikatoren. vs_1/2-Shader deklarieren jede alte Ausgabe,
  weil Pixel-Shader auch nicht geschriebene lesen.
- **`StretchRect`** als GPU-Blit.
- **Introfilm.** Das Spiel spielt ihn über seinen eigenen DirectShow-Renderer-Filter
  ab. Die Runtime verbindet ihren RGB24-Ausgabe-Pin mit diesem Filter, und ein
  Gast-Thread schiebt die Bilder in den Eingabe-Pin des Filters.
- **Recompiler.** Die `_trandisp`-Handler-Tabellen der MSVC-CRT werden zu
  Einstiegspunkten.
- **Ladepausen.**
  - Ein nativer Sprite-RLE-Entpacker, an seinen Bytes erkannt und als
    pixelgleich geprüft.
  - BGRA8-Texturen werden in der Bytereihenfolge des Spiels hochgeladen und
    tauschen die Kanäle beim Sampling.
  - `UpdateTexture` lädt direkt aus der Quelle hoch.
  - Die schlimmste Pause bei Übergängen sank von etwa 430 ms auf etwa 230 ms.

## Bekannte Probleme {#known-issues}

- In D3DX-Effekten fehlen `Get*Array`, Parameterblöcke und `CloneEffect`.
  Sie brechen mit einem benannten Fehler ab, wenn ein Spiel sie aufruft; BlazBlue tut das nicht.
- Effekte sichern und restaurieren den Device-Zustand um Begin / End nicht.
  Das Spiel verlässt sich nicht darauf.
- Auf dem Tablet bleiben außerhalb der Kämpfe Ladepausen von bis zu etwa 230 ms.
