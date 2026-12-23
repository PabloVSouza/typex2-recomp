<!-- translated from docs/Game-KOF-98-UM.md at 733af81 -->

# The King of Fighters '98 Ultimate Match

> **Übersetzung vom Stand 2026-12-23.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Game-KOF-98-UM.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

![The King of Fighters '98 Ultimate Match, in typex2-recomp](../images/kof98um.jpg)

| | |
|---|---|
| Board | Type X (2008, SNK Playmore): das erste Type-X-Spiel im Projekt |
| `games/`-ID | `kof98um` |
| Status | **Spielbar** auf macOS und in RetroArch auf Android: Attract-Modus, Münze / Start, Teamauswahl und Kämpfe mit vollständigen Stages und Ton; 60 fps auf dem Test-Tablet (schlimmste Pause etwa 120 ms in einem 5-Minuten-Lauf). Die Android-App spielt einen geskripteten Kampf mit 60 fps. |
| Programmdatei | `launcher.exe`. Die Runtime sucht zuerst `game.exe`, dann `launcher.exe`. |
| Getestetes SHA-256 | `34df7228c337bfc37bce881bef384a5bc15136b28c2fd7651c3f99fa03d507fa` (`launcher.exe`); siehe [getestete Programmdateien](Game-Status.md#tested-executables) |
| Auflösungen | 640×480 |

## Steuerung {#controls}

Gleiches Panel und gleiche Standardbelegung wie bei [KOF XII](Game-KOF-XII.md).
Der INPUT TEST des Spiels bestätigt A B C D auf den Automatentasten SHOT1, SHOT4,
SHOT2 und SHOT5. Das Testmenü öffnet sich mit der Testtaste (F2, oder Select
gedrückt halten).

## Was nötig war {#what-it-needed}

- **Fixed-Function-Grafik.** Das Spiel zeichnet teilweise mit der
  Fixed-Function-Pipeline von Direct3D (`SetFVF` und Texture Stage States, keine
  Shader). `gfx/ffp.c` erzeugt die entsprechenden vs_2_0- / ps_2_0-Shader, die
  dann den normalen Shader-Weg nehmen. Siehe [Architektur](Architecture.md).
- **Vortransformierte Vertices überspringen den Vertex-Shader.** Die Stages werden
  mit `SetFVF(XYZRHW | DIFFUSE | TEX1)` gezeichnet, während der eigene
  Vertex-Shader des Spiels noch gebunden ist. In D3D9 umgehen vortransformierte
  (XYZRHW) Vertices die Vertex-Verarbeitung, also darf die Matrix des Shaders, die
  einen 320 breiten Raum abbildet, nicht auf diese 640×480-Pixelpositionen
  angewendet werden.
- **Palettengrafik.** Sprites und Stage-Kacheln sind L8-Indextexturen, die die
  Pixel-Shader des Spiels in einer 16×256-A4R4G4B4-Palette nachschlagen.
- **Kurzlebige Threads.** Jeder Sound-Timer ist ein einmaliges `timeSetEvent`,
  das alle 16 ms neu gestellt wird. Jeder Timer-Slot behält jetzt einen
  wiederverwendbaren Thread; ein Thread pro Timer erschöpfte auf dem Tablet
  innerhalb von Minuten die Handle-Tabelle. Thread-Stacks und Thread-Blöcke werden
  außerdem freigegeben, wenn ein Thread endet; vorher ging der Adressraum nach
  etwa 30 Sekunden aus.
- **PulseEvent.** Die Sound-Threads warten auf das `PulseEvent` des Timers. Die
  alte Version mit Setzen-Abgeben-Zurücksetzen ließ sie verhungern, also gab es
  keinen Ton. Wartende vergleichen jetzt einen Pulszähler.
- **Windows-Teile.** `PostMessageA`, `wsprintfA`, `GetMessageA`, Zeichen- und
  Dialog-Stubs (ein About-Fenster hinter einem Menü, das niemand öffnen kann),
  `SetCurrentDirectoryA`, der Alias für das Debug-D3DX `d3dx9d_36.dll`,
  `D3DXGetShaderVersion`.

## Bekannte Probleme {#known-issues}

- Das Spiel lädt seine Palette mit allen neun Mip-Stufen jeden Frame neu hoch.
  Bisher ist das harmlos: Das Tablet hält 60 fps bei etwa 3 ms Spielarbeit pro
  Frame.
