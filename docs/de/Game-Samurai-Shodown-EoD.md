<!-- translated from docs/Game-Samurai-Shodown-EoD.md at 733af81 -->

# Samurai Shodown: Edge of Destiny

> **Übersetzung vom Stand 2026-12-23.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Game-Samurai-Shodown-EoD.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

![Samurai Shodown: Edge of Destiny, in typex2-recomp](../images/sse.jpg)

Samurai Shodown: Edge of Destiny (サムライスピリッツ閃, *Samurai Spirits
Sen*), SNK Playmore, 2008, Taito Type X2. `games/sse`. Getestet mit der `game.exe` mit SHA-256 `8a004756dc9ee6807738275e0fe247d14339265cb72b98008dc4bfc71555e3ab` (siehe [getestete Programmdateien](Game-Status.md#tested-executables)).

**Status: Kämpfe laufen** (macOS und Android, geskriptete Eingaben). Der
Attract-Modus mit seinen Filmen, Münze und Start, die Charakterauswahl, die
Story-Bildschirme und die Kämpfe laufen alle, mit gerenderten Stages, den
toon-schattierten Kämpfern und ihren Schatten: mit 60 fps im HD-Modus des Spiels
(1280×720) auf macOS und mit 60 fps in seinem SD-Modus (640×480) auf dem
Android-Test-Tablet, in der App und in RetroArch. Im Launcher und in der
Android-App. Ein geskripteter Arcade-Durchlauf (EASY, eine Runde) auf macOS
gewann zwei Kämpfe, verlor den dritten, setzte fort, wählte den Charakter erneut
und kämpfte weiter; die späteren Stages, der Boss und die Enden werden von keinem
Skript erreicht und warten auf einen echten Durchlauf.

## Steuerung {#controls}

Der Automat hat vier Tasten, A B C R (SHOT1-4): dasselbe Panel wie bei BlazBlue
und dieselben Pad-Belegungen, mit R statt D ([Steuerung](Controls.md)).

## Blut {#blood}

Blut ist standardmäßig aus, und GAME SETTING im Testmenü zeigt BLOOD erst an,
wenn das Spiel seine Einstellungen gespeichert hat (`sv/CONFIG.BIN`). So
funktioniert das Spiel selbst; der Recomp versteckt nichts. Zum Einschalten:

1. Das Testmenü öffnen, dann GAME SETTING, dann SAVE & EXIT. Dieses erste
   Speichern legt die Einstellungsdatei an.
2. Das Spiel neu starten und GAME SETTING wieder öffnen: BLOOD steht jetzt unter
   CONTINUE. Mit rechts auf ON stellen, dann SAVE & EXIT.

## Dateien {#files}

Der Spielordner braucht `game.exe`: Die Runtime rekompiliert diese, nicht
`launcher.exe`. Die Meshes und Texturen liegen in `Bin/` (`.K2MP`-Archive), die
kompilierten Effekte in `Shader/`, die Filme in `Bin/MOVIE` (WMV; `J_SD` enthält
die SD-Versionen).

## Was nötig war {#what-it-needed}

- **HD-Modus.** Beim Start schaut das Spiel auf die erste Funktion in der
  Funktionsliste des I/O-Boards: Ein ungerader Code, wie ihn Schaltereingänge
  (0x01) haben, wählt HD, 1280×720 mit den HD-Filmen; sonst läuft es in SD,
  640×480 (4:3). Das emulierte Board listet die Schaltereingänge zuerst, also
  läuft das Spiel in HD; für SD listet es die Münzeingänge zuerst: der Standard
  auf Android, wo ein HD-Kampf-Frame auf dem Test-Tablet etwa 16,5 ms GPU-Zeit
  braucht (die 3D-Szene in 1152×648) und der Bildschirm 35-40 fps zeigte; SD
  braucht etwa 11 ms. `X2_HD=1` / `X2_HD=0` in `x2.env` wählen. Die angebotenen
  Anzeigemodi enthalten 1280×720.
- **Der Start des I/O-Boards.** Verbreitete Kopien von `game.exe` haben den
  Aufruf, der die Abfrage des Boards einrichtet (0x40117a in `main`), und das
  Warten auf dessen erste Antwort durch NOPs ersetzt, also las `main` die Schalter
  vor jeder Abfrage, und das Spiel lief immer in SD. Der Recompiler setzt die
  ursprünglichen Befehle wieder ein, wenn er diese Bytes erkennt (`PATCHES` in
  `lift.rs`).
- **`.X`-Meshes.** Die Stages sind `.X`-Meshes: `D3DXLoadMeshFromXInMemory` liest
  binäre `.X`-Dateien (Templates, Normalen, Texturkoordinaten, Vertexfarben,
  Materialien, `DeclData`) in ein `ID3DXMesh`, dessen `DrawSubset` das Spiel
  aufruft (`hle/d3dx_mesh.c`).
- **Effekt-Zustand.** `ID3DXEffect::Begin` ohne `D3DXFX_DONOTSAVESTATE` sichert
  die Device-States, die die Passes ändern, und `End` stellt sie wieder her, wie
  D3DX.
- **D3D9-Shader-Mathematik.** Der Shader der Kämpfer fügt ein Punktlicht hinzu,
  dessen 1/Reichweite unendlich ist, wenn es keins gibt; das `cmp` der Hardware
  wählt die andere Seite ohne Arithmetik, aber die Übersetzung mischte beide
  Seiten, und inf × 0 machte die Kämpfer schwarz. `cmp` / `cnd` wählen jetzt aus
  (`mix` mit einem booleschen Vektor), und `pow(0, 0)` ist 1 wie auf
  D3D9-Hardware.
- **Shadow Maps.** Die Schatten der Kämpfer samplen eine Tiefentextur, die auf
  der NVIDIA-GPU des Type X2 einen gefilterten Tiefenvergleich liefert. Metal tut
  dasselbe (`sample_compare` in einer Shader-Variante pro Sampler, der an eine
  Tiefentextur gebunden ist), ebenso Vulkan und OpenGL (`sampler2DShadow`). Das
  Spiel setzt den Rand des Samplers auf die Bits von 1.0f, Tiefe 1 außerhalb der
  Map (beleuchtet): Vergleichs-Sampler nehmen den Rotkanal des Rands als Tiefe.
  Die Stages lesen außerdem eine Farbkopie der Map, die Tiefe in Rot, mit
  demselben Rand: Als Farbe ist das Rot 0,5, aber das schattiert den Hintergrund
  überall dort, wo er hinter der halben Reichweite des Lichts liegt (eine dunkle
  Form, die sich mit den Kämpfern bewegt), also liefert jeder Renderer Weiß, wie
  das Spiel es meint. Transparentes Schwarz hatte den Boden überall außerhalb der
  Map dunkel gelassen, ein beleuchtetes Quadrat, das den Kämpfern folgte. Andere
  Randfarben sind auf Vulkan exakt, wenn der Treiber
  `VK_EXT_custom_border_color` hat.
- **Frame-Limiter.** Vor jedem `Present` schläft das Spiel, bis 1/60 s seit dem
  Ende des letzten vergangen ist. Die Runtime taktet `Present` selbst; in
  RetroArch, wo `Present` zurückkehrt, wenn der Frame des Frontends beginnt,
  wartete jeder Core-Frame die ganze 1/60 s auf das Spiel. Der Recompiler setzt
  die Rate des Limiters auf 0, was das Spiel als kein Limit versteht.
- **Direct3D-Aufzählung.** Die Aufzählung im DXUT-Stil verwirft ein Device, dessen
  Caps `D3DPMISCCAPS_NULLREFERENCE` haben; die Caps setzen es nicht mehr, und es
  gibt nur das HAL-Device.
- **DirectInput.** `joyGetNumDevs` gibt 16 zurück (die Joysticks, die der Treiber
  unterstützt), wie Windows; 0 ließ die DirectInput-Einrichtung des Spiels
  scheitern.
- **DirectSound-Benachrichtigungen.** Das Spiel fordert von einem Puffer
  `IDirectSoundNotify` an, gibt es frei und fordert es erneut an: Das
  Notify-Interface teilt jetzt den Referenzzähler des Puffers, wie in
  DirectSound, statt freigegeben und erneut ausgegeben zu werden.
- **Swap Chains.** `GetSwapChain` / `GetNumberOfSwapChains`: die eine Chain des
  Devices.
- Kleinere HLE: eine leere Registry (Schlüssel nicht gefunden), `GetAdaptersInfo`,
  Fensterplatzierung und Hotkeys, Speicher-DCs, D3DX-Mathematik
  (`D3DXMatrixLookAtRH`, `D3DXMatrixPerspectiveFovRH`,
  `D3DXMatrixAffineTransformation`, Quaternionen, `D3DXVec3Hermite`...),
  `D3DXFillTexture`, `D3DXFrameFind`, `D3DXCreateEffectFromFileA`, die
  Textur-Loader ohne Ex.

Das Spiel öffnet `Dic32.dll`, einen Client für Chipkartenleser, nur aus Code, den
diese `game.exe` nicht ausführt.

## Bekannte Probleme {#known-issues}

- **Filme blinkten** auf Android: einzelne schwarze Frames, ein paar pro Minute in
  manchen Läufen und keine in anderen. Sie zeigten die Overlays über einem
  schwarzen Bild, wie es das Löschen beim Vulkan-Present ohne dessen Blit täte;
  das Present zeichnet das Bild jetzt in einem Pass (was auf der Mali-GPU auch
  einen Block Datenmüll neben dem 4:3-Bild entfernte). Seitdem nicht mehr gesehen,
  aber das Blinken ließ sich nie gezielt nachstellen.
- **Android in HD** (`X2_HD=1`): Ein Kampf-Frame braucht auf dem Test-Tablet etwa
  16,5 ms GPU-Zeit, daher halten Kämpfe meist 60 fps und brechen bei den großen
  Animationen (dem Rundenstart) ein. `X2_SCENE_SCALE=0.75` rendert die 3D-Szene
  mit 75 % (HUD in voller Größe): 12,7 ms, durchgehend 60 fps.
- **Ton in Zwischensequenzen** (unter Linux gemeldet,
  [#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)): Im Arcade-Modus
  bricht der Dialog der Zwischensequenz nach der zweiten Stage ab und kommt zurück,
  wenn der Kampf beginnt. Noch nicht nachgestellt.
