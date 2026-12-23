<!-- translated from docs/Debugging.md at bcb3efa -->

# Debugging

> **Übersetzung vom Stand 2026-12-20.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Debugging.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

Die `X2_*`-Switches stehen am [Ende dieser Seite](#switches); davor die
Methoden, mit denen echte Bugs gefunden wurden.

## Abstürze und falsches Verhalten {#crashes-and-wrong-behaviour}

| Symptom | Wo man nachsieht |
|---|---|
| „unimplemented import DLL!Name“ | In der passenden Tabelle in `hle/*.c` implementieren (`-vv` listet beim Laden alle auf). |
| „jump to unknown guest address“ | Code, der nur über eine Tabelle erreicht wird, die die Discovery übersehen hat. Finden Sie heraus, wer die Adresse speichert, bringen Sie `discover.rs` das Muster bei oder übergeben Sie `--entry 0xADDR`. |
| Stack-Ungleichgewicht / falsche Aufrufkonvention | Den generierten C-Code mit esp-Prüfungen um jeden Aufruf instrumentieren. |
| Prozedurale Texturen werden zu 0/255-Gittern | Eine aufgerufene Funktion, deren Flags der Aufrufer liest, wurde von `analyze_flag_exports` übersehen (x87-Helfer der MSVC-CRT). |
| „the game called DebugBreak“ | Oft eine fehlschlagende MSVC-`/RTC`-Prüfung (`_RTC_CheckEsp`, `failwithmessage`). Sehen Sie sich an, was die Prüfung vergleicht, bevor Sie die HLE beschuldigen. |
| „guest memory fault at guest address 0000000x“ | Ein Guest-Zeiger, der eigentlich ein Index oder Handle ist. Der Fault-Handler gibt den Host-Backtrace aus; symbolisieren Sie ihn. Auf Android verwenden Sie die nicht gestrippte `.sym`-Datei und die Basisadresse, die sich aus dem Frame von `on_fault` ergibt. |
| I/O ERROR / keine Eingaben | Folgen Sie dem eigenen I/O-Thread des Spiels: was er schreibt, worauf er wartet, was sein Antwort-Parser akzeptiert. |
| Spinlock hängt nur auf ARM | Annahmen über die x86-Speicherordnung; siehe `X2_TSO`. |
| Ein Worker-Thread wacht nie auf (kein Sound, ein hängender Loader) | Guest-Backtraces aufnehmen (`X2_BT=<secs>`) und den Import auflösen, in dem er wartet (`table.c`). Handshakes mit Selbst-Suspendierung / Resume und `PulseEvent`-Timer brauchen exakt die Windows-Semantik. |
| „cannot allocate guest stack“ nach einer Weile | Threads werden erstellt und nie zurückgewonnen (einmalige `timeSetEvent`-Timer sind Threads). Stacks werden freigegeben, wenn ein Thread endet; suchen Sie nach anderen Allokationen pro Thread. |
| Fehler „at 0x0“ in einem Java-Thread auf Android | Implizite Null-Prüfungen von ART, nicht unsere. Der Handler meldet nur Fehler in unserem Modul oder in Guest-Threads. |

## Grafik {#graphics}

- **Schwarzer Bildschirm, obwohl gezeichnet wird.** Verwenden Sie
  `X2_DRAWLOG=<frame>` und suchen Sie nach einem leeren Vertex-Shader-Rumpf.
  Prüfen Sie das Zielpixel nach jedem Draw und ob das Spiel seine Szene mit
  `StretchRect` kopiert.
- **Shader und Texturen untersuchen.** `X2_SHADERLOG=<id>` gibt einen
  übersetzten Shader aus, `X2_DUMPTEX=<id>` dumpt eine Textur, und F9 loggt
  jeden Draw des nächsten Frames.
- **Kompilierte Effekte.** `build/tools/fxdump [-v] game.exe` listet jeden
  eingebetteten D3DX-Effekt auf: Parameter, Passes, States, Konstantentabellen
  und Preshader.
- **Shader-Bytecode durchsuchen.** Bytecode kann Kommentare mit eigenem
  END-Token enthalten (Preshader), überspringen Sie Kommentare also immer.
- **Geometrie an der falschen Stelle oder fehlend.** Loggen Sie einige
  Vertices des Draws (Position, Farbe, Texturkoordinaten) und die
  Shader-Konstanten, die der Vertex-Shader liest. Positionen wie -0.5, 15.5,
  31.5 sind vortransformierte D3D9-Bildschirmkoordinaten, die den
  Vertex-Shader umgehen.
- **Was eine Textur wirklich enthält.** `X2_DUMPTEX=<id>@<frame>` dumpt sie,
  und `X2_UPLOADLOG=1` listet jeden Upload mit seinem Rechteck auf.

## Recompiler {#recompiler}

- **Lifter-Tests.** Prüfen Sie Änderungen am Lifter mit `tools/lifttest`, das
  gegen Unicorn vergleicht.
- **Alles neu generieren.** Generieren Sie nach jeder Änderung am Recompiler
  jedes Spiel neu und vergleichen Sie dann deterministische Bildschirme Pixel
  für Pixel.
- **Natives.** Ein nativer Ersatz muss gegenüber dem gelifteten Original
  pixelgleiche Screenshots liefern.

## Leistung {#performance}

Siehe [Android und RetroArch](Android-and-RetroArch.md#measuring). Häufig
ausgeführte Guest-Routinen erscheinen als `f_xxxxxxxx` in der Ausgabe von
`X2_PROF`. Die Warteschleife des eigenen Frame-Limiters des Spiels kann wie
Arbeit aussehen: Sie zeigt sich als Zeit in `x2_time_ns`, aufgerufen aus
einer QueryPerformanceCounter-Schleife.

## Fallstricke bei Werkzeugen {#tooling-pitfalls}

- **`perl -0pi`.** Mit `|` oder `.` im Muster hat es Text am Anfang von
  Dateien eingefügt. Verwenden Sie einen Editor oder `sed` auf einzelnen
  Zeilen, und prüfen Sie `git diff`.
- **Leiten Sie `x2recomp` nie in `head` um.** SIGPIPE bricht es mittendrin ab
  und hinterlässt ein kaputtes `gen/`.
- **Große Logs durchsuchen.** Das `grep` der interaktiven Shell kann bei
  großen Logs mit Binärbytes stillschweigend nichts ausgeben; verwenden Sie
  `/usr/bin/grep -a`.
- **Screenshots zwischen Builds vergleichen.** Attract-Modus-Frames mit
  Filmen oder zeitgesteuerten Überblendungen unterscheiden sich von Lauf zu
  Lauf. Machen Sie zuerst zwei Läufe desselben Builds und vergleichen Sie nur
  die Frames, die zwischen ihnen übereinstimmen.

## Switches {#switches}

Umgebungsvariablen, einmal beim Start gelesen. Auf Android tragen Sie sie in
die `x2.env` des Spielordners ein (ein `KEY=VALUE` pro Zeile); Logs gehen nach
logcat mit dem Tag `x2`. Der RetroArch-Core nimmt `X2_RENDERER`,
`X2_BB_SCALE`, `X2_HD`, `X2_FPS`, `X2_PAD`, `X2_TOUCH`, `X2_TOUCH_BUTTONS` und
`X2_LOG` aus seinen Core-Optionen statt aus `x2.env`.

| Variable | Wirkung |
|---|---|
| `X2_LOG=0..3` | Log-Stufe (wie -v/-vv/-vvv) |
| `X2_ACP=932` / `1252` | die ANSI-Codepage, die die Spiele sehen: 932 (Shift-JIS, wie auf dem japanischen Windows der Automaten) für KOF 2002 UM und Gouketsuji, 1252 (Latin-1) für die anderen (`cp932.c`) |
| `X2_SHOT=f1,f2,...` `X2_SHOT_PATH=x.png` `X2_SHOT_EXIT=1` | Frames als PNG speichern |
| `X2_SHOT_WINDOW=1` | Screenshots erfassen das Fenster (mit Overlays; nur GL) |
| `X2_STATE_AT=s600,l900,...` | einen Speicherstand speichern (`s`) oder laden (`l`), wenn der Frame-Zähler die jeweilige Zahl erreicht (Player) |
| `X2_STATE_PATH=file` | die Speicherstand-Datei des Players (Standard: `states/<game>.state` in seinem Datenordner) |
| `X2_FPS=1` | mit eingeschaltetem FPS-Overlay starten |
| `X2_FRAME_CLOCK=0` | die Uhren des Guests (QueryPerformanceCounter, timeGetTime, GetTickCount) in reiner Echtzeit; standardmäßig rücken sie von einem Present zum nächsten mindestens 1/60 s vor, damit die eigenen Frame-Limiter der Spiele nicht gegen das Pacing der Runtime schlagen |
| `X2_WAKE_ALL=1` | jede Änderung eines wartbaren Objekts (SetEvent, ReleaseSemaphore, ...) weckt jeden wartenden Thread, wie vor dem gezielten Aufwecken (A/B-Vergleiche) |
| `X2_RING_SPILL=0` | Vulkan: Ein voller Upload-Ring wartet auf die GPU (wie früher), statt in einem neuen Ring weiterzumachen |
| `X2_HEAP_MID=0` | libretro-Core (ELF): Blöcke von 4-256 KB vom System-Allokator statt aus den freigebbaren Größenklassen-Chunks der Instanz (A/B) |
| `X2_TOUCH=0/1` | Touch-Pad auf dem Bildschirm aus / an |
| `X2_TOUCH_BUTTONS=neogeo` / `1=a,2=c,5=b,6=d` | Tasten des Touch-Pads: nicht gesetzt die Belegung des Spiels; `neogeo` A B C D in einer Reihe (nicht SSF4); oder die Plätze 1-4 (obere Reihe) und 5-8 (untere), die jeweils Tasten wie in `X2_PAD` drücken |
| `X2_PAD=south=b,east=ab,...` | Gamepad-Tasten (south east west north l1 r1 l2 r2 l3 r3 back start misc p1-p4, und b0-b31 an einem Controller, für den SDL keine Zuordnung hat) → Automatentasten (beliebige aus a-f = A-F von KOF, 1-6 = Automaten-SHOT1-6, t Test, v Service, k Münze (gehalten: Test), s Start, `-` für keine; jedes Spiel hat einen Standard, in allen back = k und start = s); siehe `runtime/src/padmap.h` und [Steuerung](Controls.md#cabinets-and-arcade-encoders) |
| `X2_PLAYER1=<name>` / `X2_PLAYER2=<name>` | der Controller, den jeder Spieler verwendet, nach Namen (Groß-/Kleinschreibung egal, ein Name enthält den anderen; `x2-player --list-pads` listet sie auf), oder `keyboard` für keinen; nicht gesetzt oder nicht verbunden: der 1. / 2. verbundene. Nur SDL-Player (RetroArch weist Controller selbst den Ports zu) |
| `X2_PAD2=...` | die Belegung von Spieler 2 (zweiter Controller, Tastatur-Tasten von Spieler 2), gleiche Syntax wie `X2_PAD`, über dem Standard des Spiels; nicht gesetzt: Spieler 2 verwendet `X2_PAD` |
| `X2_KEYS=1west=KeyQ,2start=Enter,...` | Tastaturtasten (eigenständiger Player): `<player 1 or 2><action>=<key>`, Aktionen up down left right start coin und die Gamepad-Tasten south east west north l1 r1 l2 r2 l3 r3 (die dann drücken, was `X2_PAD` angibt); Tasten so benannt wie in Browsern (KeyboardEvent.code: KeyA, Digit1, ArrowUp, Numpad4, Semicolon), `-` für keine; ändert einzelne Einträge der Standards in [Steuerung](Controls.md) |
| `X2_PADLOG=1` | jede Änderung der Controller-Tasten loggen und was sie am Automaten drücken: Der RetroArch-Core loggt die Richtungen und RetroPad-Tasten, die das Frontend meldet, der eigenständige Player und die Android-App die SDL-Gamepad-Tasten (south, west, l1, l2 ...) und den Namen des Controllers (findet Remaps, die Tasten verschieben; im Vergleich mit `adb shell getevent -lt` Drücke oder Bewegungen, die das Frontend aufgeteilt oder verworfen hat) |
| `X2_INPUT="600:c,606:-,700:s"` | Eingaben per Skript (c Münze, s Start, udlr, a b x y 5 6 = Automaten-SHOT1-6 (KOF: A C - B D -), t Test, v Service, p F9-Aufnahme; Großbuchstaben C S U D L R A B X Y = Spieler 2) |
| `X2_DRAWLOG=<frame>[-<last>]` | jeden Draw dieser Frames loggen (GL: auch `X2_DRAWLOG_VERTS=<n>`, die ersten n Vertices jedes Draws als Floats und hex; `X2_DRAWLOG_PX=x,y[,x,y...]`, bis zu 4 Zielpixel, nach jedem Draw gemeldet, Standard 640,360, so wie glReadPixels sie liest) |
| `X2_SHADERLOG=<id>` / `X2_DUMPTEX=<id>[@frame]` `X2_DUMPDIR=dir` | einen übersetzten Shader ausgeben / eine Textur dumpen (`tex<id>-f<frame>.png`) |
| `X2_SHADER_DUMP=<dir>` | jeden Shader speichern, den das Spiel erstellt (`<hash>.vs.tok` / `.ps.tok`), für `build/tools/shadertest <glsl\|essl\|msl> <dir> <out>`, das sie alle offline übersetzt (msl: jeder vom Metal-Compiler geprüft). Spieldaten: niemals committen |
| `X2_GLPROF=1` / `X2_UPLOADLOG=1` | Wiedergabezeit pro Befehlstyp / Log der Textur- und Puffer-Uploads |
| `X2_PACELOG=1` | Frame-Pacing (Weckintervalle, Guest-Arbeit pro Frame) alle 120 Frames; Vulkan loggt außerdem einen wiedergegebenen Frame über 100 ms (`X2_PACELOG=<ms>`: über so viele; höchstens einen pro Sekunde) mit seiner Wartezeit auf den vorherigen Frame der GPU, seiner Zeit pro Befehlstyp, Upload-MB und Ring-Flushes; Metal loggt jede Pipeline, die über 2 ms gebraucht hat, mit der Shader-Kompilierung oder Wartezeit darin (Vulkan loggt diese immer) |
| `X2_MTL_EARLY=0` | Metal: jeden Shader beim ersten Draw kompilieren, der ihn braucht, einen nach dem anderen, statt in Hintergrund-Batches, sobald das Spiel sie erstellt (der Standard, seit beim ersten Spielen Hänger von bis zu 2 s durch Shader-Kompilierung gemessen wurden) |
| `X2_MTL_COLD=1` | Metal: den Shader-Einstiegspunkten jedes Laufs einen eigenen Namen geben, sodass der Shader-Cache von macOS wie beim ersten Spielen verfehlt wird; mit `X2_PACELOG=1` (jede Pipeline über 2 ms mit ihrer Shader-Zeit und eine Summe pro 120 Frames) misst es, was ein neuer Spieler erlebt |
| `X2_PREBUILD=0` | Vulkan: jede fehlende Pipeline bei ihrem Draw bauen, eine nach der anderen. Standardmäßig durchsucht ein Draw, dem seine Pipeline fehlt, den Rest seines Frames, sagt die Pipelines der anderen Draws aus ihrem aufgezeichneten State voraus und baut die fehlenden gemeinsam in Worker-Threads (aus den Hängern einer Szene wird einer; Mali kompiliert sie ohnehin nacheinander) |
| `X2_DXT_GPU=0` / `X2_LAZY_UPLOAD=0` | Vulkan: DXT-Texturen wieder auf der CPU dekodieren (Standard: auf der GPU, für GPUs ohne S3TC) / jede Textur sofort hochladen (Standard: Uploads in Texturen, die noch kein Draw gelesen hat, warten, einige MB pro Frame, bis etwas sie liest) |
| `X2_DXT_CHECK=1` | Vulkan: jede DXT-Textur, die die GPU dekodiert, zurücklesen und mit dem CPU-Decoder vergleichen, wobei abweichende Texel geloggt werden („dxt check: ...“); langsam |
| `X2_GPUTIME=1` / `=2` | GPU-Zeit pro Frame / pro Render-Target-Pass (Timer-Queries; Metal: nur `=1`, aus den Zeiten der Command Buffer) |
| `X2_AB=<frames>` `X2_AB_TEST=pipeline\|mediump` | alle `<frames>` ein Experiment umschalten; `X2_GPUTIME=1` und `X2_PACELOG=1` melden dann beide Hälften derselben Szenen |
| `X2_PROF=<secs>` `X2_PROF_OUT=file` | Sampling-Profiler der Threads der Runtime (1 ms); Offsets lassen sich gegen die nicht gestrippte `typex2_libretro_android.so.sym` auflösen |
| `X2_PROF_SLOW=<ms>` | mit `X2_PROF`: die meistbeschäftigten Adressen des Guest-Threads in jedem Frame loggen, dessen Guest-Arbeit mindestens `<ms>` gedauert hat (gelegentliche lange Frames) |
| `X2_CSPROF=1` | Critical Sections, auf die Threads am längsten warten, mit dem, was der Besitzer gerade tat |
| `X2_PIPELINE=0` | libretro: strikter Gleichschritt statt eines Frames im Flug (ein Frame weniger Latenz, Aussetzer, wenn Guest + Wiedergabe + GPU einen Frame überschreiten) |
| `X2_REPLAY_THREAD=0` | libretro, Vulkan: die Frames des Spiels innerhalb von `retro_run` wiedergeben statt in einem eigenen Thread (der Standard: Die Wiedergabe überlappt dann die Video- und Audio-Wartezeiten von RetroArch) |
| `X2_LIMITER=1` | libretro, Gouketsuji: den eigenen Frame-Limiter des Spiels behalten (standardmäßig schaltet der Core ihn ab: Er schlägt gegen die Uhr von RetroArch) |
| `X2_PS_MEDIUMP=0` | GLES: Pixel-Shader mit voller Genauigkeit (Standard fp16) |
| `X2_DXT565=0` | ohne S3TC opakes DXT1 nach RGBA8 statt nach RGB565 dekodieren |
| `X2_PRIO=0` | SetThreadPriority des Spiels ignorieren (Standard: Threads mit HIGHEST / TIME_CRITICAL bekommen die schnellen Kerne) |
| `X2_WORKERS=little` | andere Guest-Threads auf den kleinen Kernen halten |
| CMake `-DX2_ASAN=ON` | AddressSanitizer für die Runtime |
| `X2_BT=<secs>` `X2_PEEK=addr,...` | periodische Guest-Backtraces (mit den Critical Sections, die jeder Thread hält oder auf die er wartet, und dem Besitzer der erwarteten) / Speicher-Peeks |
| `X2_TRACE_READS=1` | Dateilesezugriffe loggen (Offsets per Pipe in `arc locate`) |
| `X2_CALL="addr:args"` (+ `X2_POKE`, `X2_CALL_DELAY`) | eine Guest-Funktion aufrufen |
| `X2_GIL=1` | Guest-Threads serialisieren |
| `X2_RENDERER=gl` / `metal` / `vulkan` | der Renderer. Linux und Windows: standardmäßig Vulkan im eigenständigen Player und im RetroArch-Core (der Core übernimmt die Vulkan-Funktionen von RetroArch, `X2_VK_LOAD`, und lädt daher auch auf einem Computer ohne Vulkan-Treiber, wo die auf OpenGL gesetzte Core-Option Renderer ihn bei GL hält); `gl` wählt OpenGL 3.3. Android: standardmäßig Vulkan (`gfx/gfx_vk.c`, Vulkan 1.3, Shader von `gfx/glsl_spv.c` zu SPIR-V kompiliert; die App, und der RetroArch-Core über den Vulkan-Treiber von RetroArch, zu dem er selbst wechselt, wenn der Treiberwechsel aktiviert ist); `gl` wählt OpenGL ES (die App fällt auch ohne Vulkan 1.3 darauf zurück). macOS: standardmäßig Metal (`gfx/gfx_metal.m`, eigenständige App; GL, wenn es kein Metal-Gerät gibt), `gl` für OpenGL 3.3. Vulkan: `X2_GPUTIME=1` (GPU-ms pro Frame), `X2_PS_MEDIUMP=0`, `X2_DXT565=0` wie bei GL. Vulkan und Metal zeichnen auch die FPS- und Touch-Overlays. Metal: Die deterministischen Regressions-Frames stimmen Pixel für Pixel mit GL überein. `X2_DRAWLOG`, `X2_DUMPTEX` (BGRA8 / R8), `X2_SHADERLOG` (gibt MSL aus) und `X2_UPLOADLOG` funktionieren damit |
| `X2_VK_VALIDATE=1` | Vulkan, eigenständiger Player (Windows, Linux, die Android-App): die Validierungsschicht von Khronos mit Synchronisationsvalidierung, ihre Meldungen in unserem Log („vulkan validation ...“; jede Meldungs-ID höchstens 3-mal, insgesamt 500). Braucht die Schicht: unter Windows / Linux das [Vulkan SDK](https://vulkan.lunarg.com/sdk/home); auf Android die Debug-App mit `libVkLayer_khronos_validation.so` (aus dem `android-binaries`-Release von Khronos), per `run-as` in ihren Datenordner kopiert, und `settings put global enable_gpu_debug_layers 1`, `gpu_debug_app com.typex2.recomp.dev`, `gpu_debug_layers VK_LAYER_KHRONOS_validation` (die drei danach löschen). Um ein Mehrfaches langsamer |
| `X2_VSYNC=1` / `X2_NOPRESENT=1` | Präsentation mit VSync / nie präsentieren (Headless-Läufe, verborgenes Fenster; `SDL_AUDIO_DRIVER=dummy` für Stille hinzufügen) |
| `X2_BB_SCALE=n` | den Backbuffer mit n× rendern (Standard: das größte Vielfache, das in 1280×1024 passt, also bekommen 640×480-Spiele 2×; Gouketsuji 1×, da es seine Sprites in seiner eigenen Auflösung aufbaut) |
| `X2_HD=0` / `=1` | Type-X2-Spiele in ihrem SD-Modus (640×480) oder HD (1280×720 / 1280×768); Standard HD, außer Samurai Shodown: Edge of Destiny auf Android (SD). Die Spiele leiten HD aus der ersten Funktion in der Feature-Liste des I/O-Boards ab, deshalb listet das emulierte Board für SD seine Münzeingänge zuerst. SSF4 AE, BlazBlue CT und Samurai Shodown EoD legen in SD ein 4:3-Bild an; KOF XII (16:9), BlazBlue CS und Persona 4 Arena (5:3) zeichnen ihr Breitbild zwischen Balken, und die Frontends zeigen nur diesen Streifen (`x2_picture_height`). KOF XIII hat nur 1280×768, die anderen Spiele nur 640×480 |
| `X2_ASPECT=stretch` / `4:3` / `16:9` | die Form des Bildes im Fenster: gestreckt, um es zu füllen, oder eine feste Form; Standard ist die eigene Form des Bildes (alle drei Renderer, `gfx_present_fit`; nicht der RetroArch-Core, wo die Seitenverhältnis-Einstellung von RetroArch gilt) |
| `X2_DISPLAY_MODE=640x480[@60]` | Vollbild schaltet die Anzeige in den nächstliegenden Modus, den sie hat (ein CRT in der Auflösung des Spiels); Standard ist der Modus des Desktops |
| `X2_EXCLUSIVE=0` | Windows, OpenGL: Vollbild ohne gewählten Anzeigemodus als randloses Fenster, das den Bildschirm bedeckt (Standard: exklusives Vollbild im Modus des Desktops; ältere AMD-Treiber flackern mit dem randlosen Fenster, [#19](https://github.com/PabloVSouza/typex2-recomp/issues/19)) |
| `X2_DISCORD=0` | keine Discord Rich Presence (Desktop-Player: Standardmäßig erscheinen Spiel und Spielzeit im Profil von Spielern mit laufender Discord-Desktop-App, über deren lokalen Socket / Pipe; `discord.c`); der Launcher schreibt es über Einstellungen → Allgemein. Auch aus mit `X2_NOPRESENT` |
| `X2_FULLSCREEN=1` | x2-player ohne `--game-lib` gestartet (siehe [Launcher](Launcher.md#playing-without-the-launcher)): im Vollbild starten, wie `-f`; der Launcher schreibt es in die Einstellungen, die er für diesen Fall vorhält |
| `X2_DATA=<folder>` | Der Datenordner des Launchers, für den Launcher und für x2-player, wenn ohne `--game-lib` gestartet (der Player nimmt auch `--data <folder>`); Standard: portabel, gewählt oder der App-Datenordner des Betriebssystems ([Der Datenordner](Launcher.md#the-data-folder)) |
| `X2_SCENE_SCALE=<0.5-1>` | optional: die eigenen Render-Targets und Tiefenpuffer des Spiels (die 3D-Szene und ihre Effekte) mit diesem Bruchteil ihrer Größe rendern, für weniger GPU-Arbeit; die in Backbuffer-Größe (HUD, Vollbild-Passes) und kleine behalten ihre. Samurai Shodown EoD in HD auf dem Testtablet: `0.75` hält 60 fps (GPU 12.7 ms gegenüber 16.5) |
| `X2_NO_S3TC=1` | DXT-Texturen auf der CPU dekodieren (Standard auf GPUs ohne S3TC) |
| `X2_FONT=file.ttc` | Schrift für GDI-Text, wo CoreText nicht verfügbar ist (Standard: Noto Sans CJK) |
| `X2_AUDIOLOG=1` | Audio-Spitzenpegel alle 2 s |
| `X2_AUDIO_DUMP=<file.wav>` | alles, was das Spiel mischt (Sound, Filme, Musik), in eine 32-Bit-Float-Stereo-WAV schreiben; lesbar, auch wenn der Lauf abgebrochen wird. Messen Sie sie mit `astats` von ffmpeg |
| `X2_SOUNDFONT=<file.sf2>` | die General-MIDI-SoundFont für MIDI-Musik (DirectMusic: Chaos Breaker) statt der im Build des Spiels eingebetteten |
| CMake `-DX2_FN_TRACE=ON` / `-DX2_WATCH=ON` + `X2_WATCH=lo-hi` | Ringpuffer der Funktionseintritte / Watchpoints auf Schreibzugriffe |
| CMake `-DX2_TSO=0/1/2` | Guest-Speicherordnung auf ARM: keine / volle TSO / nur Release-Stores (Android-Standard) |
| CMake `-DX2_GEN_OPT=n` | Optimierungsstufe des generierten Codes (Android-Standard 2, Desktop 1) |
