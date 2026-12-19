<!-- translated from docs/Architecture.md at dbe9f70 -->

# Architektur

> **Übersetzung vom Stand 2026-12-18.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Architecture.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

```
game.exe ──x2recomp──► games/<id>/gen/*.c ──clang──► x2gen_<id> (objects) ─┬─► x2-<id> (desktop executable)
                                                                           ├─► x2-<size>-<entry>.so (game pack for the Android app)
runtime/ (C): memory, threads, Win32/D3D9/DSound/DirectShow,               └─► typex2_libretro (all games)
              JVS I/O, GL renderer; SDL3 or libretro platform layer
```

## Recompiler (`recompiler/`, Rust, Capstone) {#recompiler-recompiler-rust-capstone}

1. **Discovery** (`discover.rs`). Rekursiver Abstieg vom Einstiegspunkt, von
   Exporten, relozierten Codezeigern und bekannten Tabellenmustern aus findet
   jede Funktion.
   - `_trandisp`-Deskriptoren der MSVC-CRT werden zu Einstiegspunkten.
   - Lücken zwischen bekannten Funktionen werden als Kandidaten ausprobiert,
     jede einmal.
   - Code, den die Discovery trotzdem verpasst, zeigt sich zur Laufzeit als
     „jump to unknown guest address“. Übergeben Sie `--entry 0xADDR` oder
     bringen Sie der Discovery das Muster bei.
2. **Lifting** (`lift.rs`, SSE und MMX in `lift_vec.rs`). Jede x86-Funktion wird zu einer C-Funktion.
   - **Register und Flags.** Allgemeine Register und EFLAGS sind lokale
     C-Variablen; der Compiler entfernt tote Flag-Berechnungen.
   - **FPU und Vektoren.** x87 wird mit doubles modelliert; SSE und MMX
     verwenden Unions.
   - **Aufrufe.** Direkte Aufrufe sind C-Aufrufe; indirekte Aufrufe laufen
     über den Dispatcher der Runtime.
3. **Flag-Analyse** (`Lifter::analyze_flag_exports`):
   - *Flag-Exporteure* sind aufgerufene Funktionen, deren Flags der Aufrufer
     liest, etwa die x87-Helfer der MSVC-CRT.
   - *Flag-Importeure* sind Funktionen, die Flags lesen, die ihr Aufrufer
     gesetzt hat, etwa `_RTC_CheckEsp` von MSVC `/RTC`. Ihre Aufrufer sichern
     die Flags vor dem Aufruf, und die aufgerufene Funktion lädt sie beim
     Eintritt neu.
4. **Natives und Patches.**
   - Häufig ausgeführte Bibliotheksroutinen, an ihren Bytes erkannt, werden
     durch C-Versionen in `runtime/src/natives.c` ersetzt: zlib `inflate_fast`,
     ein Byte-Fill und beide Sprite-RLE-Expander von BlazBlue.
   - Byte-Patches korrigieren Verhalten, das unter der Runtime falsch ist,
     etwa die Warteschleife des Frame-Limiters von SSF4.
   - `--no-natives` liftet stattdessen den Originalcode.
5. **Ausgabe** landet in `games/<id>/gen/`: `funcs_*.c`, `funcs.h`, `table.c`
   und `report.txt` mit den nicht unterstützten Instruktionen. Fälschlich als
   Code gelesene Daten erscheinen dort als `outsb` / `insd` / `aas`, was
   harmlos ist.

`tools/lifttest` führt den Lifter als Differenztest gegen Unicorn aus.

## Runtime (`runtime/`, C11) {#runtime-runtime-c11}

| Teil | Dateien |
|---|---|
| Guest-Speicher: 4 GiB reserviert, PE-Laden, Import-Bindung | `mem.c`, `loader.c` (`hle_modules[]` ordnet DLL-Namen Tabellen zu) |
| Threads, Synchronisation, der Dispatcher für indirekte Aufrufe | `thread.c`, `dispatch.c`, `hle/k32_sync.c` |
| Win32 | `hle/k32_*.c`, `hle/user32.c`, `hle/gdi32.c`, ... |
| Direct3D 9, D3DX, Effekte | `hle/d3d9.c`, `hle/d3dx9.c`, `hle/d3dx_effect.c`, `gfx/fx.c` |
| Shader-Übersetzung | `gfx/sm3_glsl.c` (Bytecode → GLSL / MSL / Vulkan GLSL), `gfx/d3dasm.c` (Assembly, ps_1_x → ps_2_0), `gfx/hlsl_glsl.c` (HLSL-Quelltext), `gfx/glsl_spv.c` (Vulkan GLSL → SPIR-V, ohne externen Compiler) |
| Fixed-Function-Pipeline | `gfx/ffp.c`: FVF → Vertex-Deklaration, Vertexformat und Texture-Stage-States → generierter vs_2_0- / ps_2_0-Bytecode (pro State in `hle/d3d9.c` gecacht); seine Konstanten liegen in reservierten Registern (c248-c252, ps c222), in die vor dem nächsten Shader-Draw des Spiels dessen eigene Werte zurückgeschrieben werden |
| Renderer | `gfx/gfx_gl*.c`: Befehle, die der Guest pro Frame aufzeichnet und die im Plattform-Thread wiedergegeben werden |
| Sound, Filme | `hle/dsound.c`, `hle/dmusic.c` (MIDI-Musik), `hle/xact.c`, `hle/dshow.c`, `video_ffmpeg.c` |
| Eingaben | `jvs.c` (das Board), `padmap.c` (Gamepads, `X2_PAD`, `X2_INPUT`) |
| Frontends | `platform_sdl.c` (eigenständig), `platform_libretro.c` (Core), `boot.c` (gemeinsamer Start) |
| Profiling | `prof.c` (`X2_PROF`), Pacing- / GPU-Timer in den Plattformschichten |

HLE-Funktionen folgen einem Muster:
- Signatur `static void Name(X2Cpu *c)`;
- Argumente werden mit `ARG(n)` gelesen, das Ergebnis mit `RET(v)` zurückgegeben;
- mit ihrer stdcall-Argumentanzahl in der `X2Hle`-Tabelle des Moduls aufgeführt.

## Threads und Frames {#threads-and-frames}

- **Guest-Threads.** Jeder Guest-Thread ist ein Host-Thread, und sie laufen
  parallel.
- **Frames.** Der Haupt-Thread des Spiels zeichnet jeden Frame auf. In der
  eigenständigen App gibt der Plattform-Thread ihn mit dem Renderer (Metal,
  Vulkan oder GL) wieder. Im Core übernimmt `retro_run` sowohl die Wiedergabe
  als auch den Takt des Guests, mit einem Frame im Flug: Der Guest berechnet
  Frame N+1, während RetroArch Frame N anzeigt.
- **Eine Sitzung beenden.** Guest-Threads lassen sich nicht abbauen. Beim
  Entladen von libretro parken sie bei ihrem nächsten Import-Aufruf; der
  Guest-Adressraum wird als unzugänglich neu gemappt (Seiten freigegeben),
  ebenso die Heap-Blöcke ab 4 KB auf ELF-Plattformen (`heap.c`, der Core mit
  `--wrap=malloc,...` gelinkt). Ein geparkter Thread, der sie berührt, löst
  einen Fehler aus und bleibt geparkt.
- **Spiele wechseln.** Der Zustand der Runtime ist global, deshalb läuft
  jedes Spiel nach dem ersten in einer frischen Instanz der Core-Bibliothek
  (Android: `ANDROID_DLEXT_FORCE_LOAD`; anderswo eine temporäre Kopie), und
  die `retro_*`-Einstiegspunkte der Instanz, die RetroArch geladen hat,
  leiten an sie weiter.
- **Reset.** Genauso: Das Spiel startet in einer frischen Instanz neu.
  RetroArch behält seinen Videokontext über einen Reset hinweg, deshalb
  zerstört die laufende Instanz zuerst ihre Vulkan-Objekte und gibt deren
  Speicher frei (`gfx_vk_release`), die neue übernimmt den Kontext, statt
  einen anzufordern, und die ersetzte Instanz leitet die Kontext-Callbacks
  von RetroArch an sie weiter.

## Speicherstände {#save-states}

`savestate.c`; die Sicht der Spieler unter [Speicherstände](Save-States.md).

- **Was ein Speicherstand enthält.** Generierter Code sichert die
  Guest-Register bei jedem Aufruf in das `X2Cpu` des Threads, sodass der
  Guest-Zustand eines Threads bei einem Import-Aufruf aus seinem `X2Cpu` plus
  dem Guest-Speicher besteht. Ein Speicherstand enthält:
  - jede allokierte Guest-Seite sowie die Regionstabelle und die Heap-Listen;
  - die Register jedes Threads;
  - die Handle-Tabelle: Events, Mutexe und Semaphoren mit ihrem Zustand sowie
    Dateien mit Pfad und Offset;
  - die Referenzzähler der COM-Objekte;
  - den Zustand des D3D9-Geräts, die Wiedergabe der DirectSound-Puffer und
    die Guest-Uhr.
- **Was er nicht enthalten kann.** Jede Guest-Funktion, in der sich ein
  Thread befindet, ist ein C-Frame auf seinem Host-Stack. Ein Speicherstand
  wird daher nur in Threads wiederhergestellt, deren Host-Stacks dieselbe
  Kette von Frames aus generiertem Code enthalten (Rücksprungadressen,
  relativ zum Modul verglichen). Die Host-Objekte hinter Handles und
  COM-Objekten (Texturen, Puffer) werden ebenfalls nicht gespeichert: Ein
  Speicherstand braucht den Lauf, in dem er erstellt wurde. Objekte, die nach
  dem Erstellen eines Speicherstands freigegeben werden, bleiben eine Weile
  erhalten (bis zu 4096 `keep`-Objekte; ihr Guest-Speicher wird wie üblich
  freigegeben), sodass das Laden sie zurückholen kann.
- **Threads anhalten.** Jeder Thread muss an einem reproduzierbaren Punkt
  anhalten, sonst fände kein Ladevorgang sie dort, wo der Speicherstand sie
  hat.
  - Der Thread, der Frames präsentiert, hält nur in Present an
    (`gfx_present`, auch innerhalb seiner Wartezeiten auf den Renderer und
    das Frontend). Er darf dort Critical Sections halten.
  - Die anderen laufen weiter, bis er angehalten hat, da er sie für seinen
    Frame brauchen könnte. Dann halten sie dort an, wo sie warten, ohne eine
    Section zu halten.
  - Ein Thread, der beim Betreten einer Section blockiert, gilt als
    angehalten. Seine Kette wird aufgezeichnet, bevor er blockiert.
  - Ein Ladevorgang wartet, bis jeder Thread die Kette und die Sections
    erreicht, die er im Speicherstand hat. Ein Worker, der woanders steht,
    wird in späteren Frames erneut versucht.
- **Frontends.** Der Player speichert aus einem Worker-Thread in eine Datei
  (F5 / F7, `X2_STATE_AT`). Der Core serialisiert im Speicher auf dem Thread
  von RetroArch. Er meldet `SINGLE_SESSION` und lehnt einen Speicherstand pro
  Frame ab (Rewind, Run-Ahead).

## Der libretro-Core {#the-libretro-core}

- **Linken.** Der generierte Code jedes Spiels wird teilweise zu einem Objekt
  mit lokalisierten Symbolen gelinkt. Ein `X2GameTables`-Deskriptor pro Spiel
  benennt das Spiel.
- **Das Spiel wählen.** Der Core wählt das Spiel anhand des PE-Headers der
  `game.exe`, die er bekommt.

## Grenzen {#limits}

- **Speicherstände** lassen sich nur in dem Lauf laden, in dem sie erstellt
  wurden, auf demselben Bildschirm und nicht während Filmen (siehe oben).
- **Strukturierte Ausnahmen** (`RaiseException`, C++ `throw`) werden nicht an
  den Guest weitergereicht.
- **Speicherordnung.** Guest-Threads laufen wirklich parallel. Auf ARM sind
  gemeinsam genutzte (nicht auf dem Stack liegende) Guest-Schreibzugriffe
  Release-Stores (und Lesezugriffe Acquire, mit `X2_TSO=1`), sodass Code, der
  sich auf die Ordnung von x86 verlässt (die Spinlocks der Spiele), korrekt
  bleibt.
- **GDI-Text** verwendet auf Android stb_truetype: Fette Schriftschnitte
  werden nur um ein Pixel verstärkt und wirken daher leichter als auf macOS
  (CoreText).
- **D3DX-Effekte:** `Get*Array`, Parameterblöcke und `CloneEffect` sind nicht
  implementiert und brechen mit einem benannten Fehler ab, wenn ein Spiel sie
  aufruft.

Probleme einzelner Spiele stehen auf der Seite des jeweiligen Spiels
([Spielstatus](Game-Status.md)).
