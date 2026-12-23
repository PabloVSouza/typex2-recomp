<!-- translated from docs/Game-SSF4-AE.md at 733af81 -->

# Super Street Fighter IV Arcade Edition

> **Übersetzung vom Stand 2026-12-23.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Game-SSF4-AE.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

![Super Street Fighter IV Arcade Edition, in typex2-recomp](../images/ssf4ae.jpg)

| | |
|---|---|
| Board | Type X2 (2010, Capcom) |
| `games/`-ID | `ssf4ae` |
| Status | **Spielbar** auf macOS. **Spielbar** in RetroArch auf Android: 60 fps mit Vulkan (GPU etwa 12 ms pro Frame in Kämpfen auf dem Galaxy Tab A11). Die Android-App ist nicht getestet. |
| Programmdatei | `game.exe` |
| Getestetes SHA-256 | `23b91933652b62d35ce86c268bea4d57f7497d786dd267e266416d8df4203f3e` (`game.exe`); siehe [getestete Programmdateien](Game-Status.md#tested-executables) |
| Auflösungen | 1280×720 (HD); 640×480 (SD, ein 4:3-Bild) |

## Steuerung {#controls}

Sechs Tasten:

| Automatentaste | Angriff |
|---|---|
| SHOT1 | LP |
| SHOT2 | MP |
| SHOT3 | HP |
| SHOT4 | LK |
| SHOT5 | MK |
| SHOT6 | HK |

Standard-Pad-Belegung:

| Pad-Tasten | Angriffe |
|---|---|
| Y X R1 | LP MP HP |
| B A R2 | LK MK HK |
| L1 | alle drei Schläge |
| L2 | alle drei Tritte |

Auf einem 8-Tasten-Stick mit den Reihen L1 Y X R1 / L2 B A R2 passt die
Standardbelegung bereits (L1 / L2 alle Schläge / Tritte), wie in RetroArch:

```
X2_PAD=l1=123,west=1,north=2,r1=3,l2=456,south=4,east=5,r2=6
```

## Was nötig war {#what-it-needed}

- **Shader.** D3D9-Shader-Assembly (`gfx/d3dasm.c`), übersetzt wie Bytecode.
- **Mehrere Render-Targets.** Ohne sie fehlte der Bloom.
- **Netzwerk.** Winsock-Stubs melden das Netzwerk als nicht verfügbar. Dies ist
  der "Stand-alone"-Build, daher ist das Link-Spiel aus.
- **Frame-Limiter.** Das Spiel kreist auf `QueryPerformanceCounter`, bis 1/60 s
  vergangen ist. Gegen RetroArchs eigene Uhr verlor das Frames, daher überspringt
  ein Byte-Patch in `lift.rs` die Schleife.
- **Audio-Thread.** Der Audiomixer läuft mit TIME_CRITICAL-Priorität. Weil
  `SetThreadPriority` beachtet wird, landet er auf den großen Kernen, und der
  Haupt-Thread wartet weniger auf dessen Locks.
- **GPU-Arbeit auf Android.**
  - Alpha-Test wird nur in Shader-Varianten kompiliert, die ihn brauchen, was
    Early-Z aktiv hält: Kämpfe sanken von 15,0 auf 11,6 ms GPU-Zeit pro Frame.
  - fp16-Pixel-Shader.
  - RGB565 für deckende DXT1-Texturen.

## Bekannte Probleme {#known-issues}

- Mit OpenGL (`X2_RENDERER=gl`) sind einige Stages auf dem Galaxy Tab A11 (Mali-G57 MC2) GPU-gebunden bei 50-55 fps.
- Nur die finale Version (2012, 1.1) wird unterstützt. Frühe Builds wie v1.0 Export
  verschlüsseln ihre Datendateien (TXAC) mit einem Schlüssel, den der Launcher nicht
  herunterlädt, und bleiben bei "Initializing..." stehen
  ([#11](https://github.com/PabloVSouza/typex2-recomp/issues/11)).
- Das Link-Spiel ist aus: Dies ist der Stand-alone-Build.
- Die separate englische Tonspur des Introfilms ist nicht in den Dateien dieses Builds.
- RetroArch auf Android: MP+MK (Focus Attack) und Würfe brauchen RetroArchs
  *Input Block Timeout* auf 2 ms. Beim Standardwert 0 erreichen bei einem Stick, der
  beide Tasten im selben Moment meldet, die beiden den Core 16-31 ms auseinander
  (`X2_PADLOG=1` gegen `getevent`), was das Spiel als zwei Eingaben wertet
  ([Details](Android-and-RetroArch.md#the-retroarch-core)).
