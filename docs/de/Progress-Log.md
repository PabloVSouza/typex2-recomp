<!-- translated from docs/Progress-Log.md at 0066c46 -->

# Fortschrittsprotokoll

> **Übersetzung vom Stand 2026-12-19.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Progress-Log.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

Meilensteine, die neuesten zuerst. `git log` enthält die Details.

## 2026-12-19: Discord Rich Presence {#2026-12-19-discord-rich-presence}

- Der Desktop-Player zeigt Spiel und Spielzeit im Discord-Profil, über die lokale IPC der Discord-App (ein Unix-Socket, unter Windows eine Named Pipe), in C in einem eigenen Thread geschrieben (`runtime/src/discord.c`) statt mit Discords proprietärem SDK. Der Deskriptor jedes Spiels trägt jetzt seinen Titel (`X2GameTables.title`, aus der Label-Kette in `runtime/CMakeLists.txt`). Aus mit `X2_DISCORD=0` oder in Einstellungen → Allgemein im Launcher.

## 2026-12-19: Automaten und Arcade-Encoder ohne Fork {#2026-12-19-cabinets-and-arcade-encoders-without-a-fork}

- Ein Fork hatte den Eingabecode an seinen eigenen Stick angepasst; jetzt passt die Tastenbelegung ohne Codeänderung zu jedem Automaten: `X2_PAD` nimmt Münze (`k`) und Start (`s`) als Ziele, belegt back, start, misc und die vier Paddles und nennt die Tasten eines Controllers, für den SDL keine Gamepad-Zuordnung hat, `b0`-`b31`. Ein solcher Controller wird als einfacher Joystick geöffnet (Hat oder erste Achsen als Stick); die Rohtasten eines zugeordneten Gamepads zählen nur, wo `X2_PAD` sie nennt, und nur, wenn SDL für denselben Druck keine Gamepad-Taste meldet.
- Im RetroArch-Core folgen Select und Start `back` und `start` aus derselben Belegung. Der Layout-Editor des Launchers hat Zeilen für Münze und Start und liest Rohtasten über Zuweisen.

## 2026-12-18: Unser eigener GLSL → SPIR-V-Compiler; kein C++ mehr im Build {#2026-12-18-our-own-glsl-spir-v-compiler-no-c-left-in-the-build}

- `gfx/glsl_spv.c` (etwa 2.700 Zeilen C) ersetzt glslang im Vulkan-Backend: ein Präprozessor, ein Parser und ein SPIR-V-1.3-Generator für die GLSL-Teilmenge, die unsere Übersetzer und die eigenen Shader des Backends nutzen (std140- / std430-Blöcke, Push-Constants, Sampler einschließlich Schatten-Samplern, strukturierter Kontrollfluss, an ihren Aufrufen eingefügte Benutzerfunktionen, Konstantenfaltung). Der Build kompiliert kein eigenes C++ mehr: Das Wurzelprojekt ist reines C, und der Android-Core linkt libc++ nicht mehr (SDL kompiliert auf Android noch seine wenigen eigenen C++-Dateien).
- Offline gegen glslang geprüft: alle Shader, die aus den 14 Spielen gedumpt wurden (plus die DXT- und Overlay-Shader des Backends), in allen Define-Varianten, 3.143 Module: alle bestehen `spirv-val --target-env vulkan1.1`, und die Anzahl der Operationen stimmt mit glslang überein (nach Inlining seiner Ausgabe), außer bei Selects für seiteneffektfreie `?:`. Die RelaxedPrecision-Dekorationen stimmen bei jeder arithmetischen Operation der mediump-Varianten mit glslang überein.
- Auf dem Tablet (Vulkan): KOF XII, XIII, XIII Climax, BlazBlue CS, KOF MI RA und KOF 2002 UM laufen im Attract-Mode ohne einen Kompilierfehler; das Video von KOF MI RA stimmt mit dem GL-Renderer überein. Der SPIR-V-Cache heißt jetzt `vk-spv.pack` (die alten glslang-Caches werden beim Laden gelöscht).

## 2026-12-18: Der Recompiler in Rust {#2026-12-18-the-recompiler-in-rust}

- `x2recomp` (2.300 Zeilen C++) und die C++-Werkzeuge (`arc`, `kofarc`, `lifttest`) sind jetzt Rust, in einem Cargo-Workspace im Wurzelverzeichnis des Repositorys (der Launcher bleibt ein eigenes Cargo-Projekt). Die Sprachen des Projekts sind C (Runtime) und Rust (Recompiler, Werkzeuge, Back-End des Launchers), dazu TypeScript für das Front-End des Launchers. glslang, für Vulkan in die Runtime gelinkt, ist das einzige verbleibende C++, und es stammt von Dritten.
- Eine zeilengenaue Portierung: Capstone über seine rohe C-API (`capstone-sys`, das das mitgelieferte Capstone 5.0.6 aus dem Quelltext baut), dieselben Maps und Sets in derselben Reihenfolge, dieselben Formatstrings. Geprüft gegen den C++-Build mit demselben Capstone: Alle 13 Spiel- und Launcher-Executables ergeben byte-identische `gen/`-Ausgaben (auch mit `--no-natives` und `--entry`), der Testgenerator des Lifters schreibt identische `tests.c`-Dateien, und `lifttest` gibt für die 2.362 Tests von SSF4 AE mit denselben Zufallseingaben identische Ergebnisse aus (`std::mt19937` portiert). Die `gen/`-Ordner des früheren Builds mit Capstone 5.0.9 aus Homebrew sind ebenfalls identisch.
- `kofarc` entschlüsselt TXAC wie bisher über das `txac.c` der Runtime und findet den Schlüssel selbst (kein `dirent.h` unter MSVC); `arc` entpackt mit `flate2`. CMake ruft für jedes Programm cargo auf und kopiert es an seinen alten Pfad (`build/recompiler/x2recomp`, `build/tools/arc`, ...), sodass Kit, CI und Dokumentation ihre Pfade behalten; `X2_FETCH_CAPSTONE` und die Capstone-Pakete entfallen.

## 2026-12-17: Konsolen-Controllerbelegungen als Standard {#2026-12-17-console-controller-layouts-by-default}

- Die Standard-Gamepad-Belegung jedes Spiels (`padmap.c`, `controls.ts` des Launchers) ist jetzt die seiner PS3- / Xbox-360-Version, aus den Handbüchern und Guides der Konsolenfassungen: jedes KOF wie KOF XII / XIII (A C auf Square Triangle, B D auf Cross Circle, L1 A+C, L2 B+D, R1 A+B, R2 C+D); die PS3-Facebuttons von BlazBlue CS für BlazBlue CT / CS, Chaos Breaker und Samurai Shodown EoD (A B C D auf Square Triangle Circle Cross); die eigene von Persona 4 Arena (A B C D auf Square Cross Triangle Circle). Der Standard von SSF4 AE war bereits der der PS3.
- Für keine Konsole gefunden: die vollständigen Tastenbelegungen von Samurai Shodown Sen und Dark Awake (der PS3-Port von Chaos Breaker), die Schultertasten von KOF '98 UM und 2002 UM; diese Spiele folgen ihrer Familie.

## 2026-12-14: Die MIDI-Musik von Chaos Breaker (DirectMusic) {#2026-12-14-chaos-breakers-midi-music-directmusic}

- Chaos Breaker spielt seine 38 BGM-Stücke (`sound/midi/NN.mid`) über DirectMusic 8 ab; `CoCreateInstance(CLSID_DirectMusic)` schlug fehl, sodass das Spiel abgesehen von seinen Soundeffekten stumm lief (gemeldet in [#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).
- Was das Spiel nutzt, aus seinem Code gelesen: `IDirectMusic8` (`SetDirectSound`, `GetDefaultPort`, `Activate`, `EnumPort`), die Performance (`InitAudio`, `PlaySegmentEx`, `StopEx`, `CloseDown`, `GUID_PerfMasterVolume` für Lautstärke und Überblendungen), den Loader (`GetObject` aus dem Speicher) und Segmente (`SetRepeats`, Schleifen über das ganze Segment). Jeder Stückwechsel baut alles ab und neu auf.
- `hle/dmusic.c` implementiert diese Objekte mit einem Sequencer auf TinySoundFont (MIT, `tsf.h` / `tml.h`), gemischt von `x2_dsound_mix`, sodass die Musik der Audio-Uhr folgt. Die SoundFont ist GeneralUser GS 2.0.3, mit `.incbin` (`x2/embed.h`) in die Bibliothek des Spiels eingebettet und über neue `X2GameTables`-Felder referenziert; CMake und der Launcher laden sie aus dem Release-Asset des Projekts herunter und prüfen ihren SHA-256.
- Pegel, gemessen mit dem neuen WAV-Dump `X2_AUDIO_DUMP`: Bei 0 dB erreichte die Attract-Musik Spitzen von +5 dBFS, etwa 10 dB über den Soundeffekten der Kämpfe; der Synthesizer rendert jetzt mit -12 dB (Musik um -21 dB RMS, Spitzen -6 bis -10 dBFS bei der Standard-Gesamtlautstärke des Spiels von -3.7 dB).
## 2026-12-11: Der Datenordner lässt sich verschieben; Vulkan im Desktop-RetroArch-Core {#2026-12-11-the-data-folder-can-move-vulkan-in-the-desktop-retroarch-core}

- **Info → Datenordner → Ändern…** ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15): Einstellungen und Builds auf demselben Laufwerk wie die Spiele, erhalten über eine Neuinstallation des Betriebssystems hinweg):
  - `datadir.rs` ermittelt den Ordner: `X2_DATA`, dann `portable.txt` neben der App (Windows: der Ordner des Launchers; Linux: der des AppImage) für `data/` dort, dann der Pfad in `data-folder.txt` im Standardordner, dann der Standard. `data_dir()` von `x2-player` folgt derselben Reihenfolge.
  - Beim Ändern werden nur die Elemente des Launchers verschoben (der Speicher der Web-View teilt sich unter Linux den Standardordner), über Laufwerke hinweg wird kopiert, wobei die Symlinks von LLVM erhalten bleiben, `work/build` wird verworfen (CMake-Caches enthalten ihren Pfad), dann startet die App neu. Ein Ziel, das bereits eine `config.json` hat, wird übernommen, ohne etwas zu verschieben.
  - Unit-Test: Verschieben, Ablehnungen (fremde Dateien, ein Ordner innerhalb des aktuellen), Übernehmen, Zurückverschieben. Der Player fand eine Bibliothek und ihre Einstellungen über `data-folder.txt` unter einem Scratch-HOME und fiel auf den Standard zurück, wenn der Ordner fehlte.
- **Vulkan im Desktop-RetroArch-Core** (Linux, Windows; ein Schritt zu einem Raspberry-Pi-Core):
  - Der Vulkan-Pfad des Cores (die Aushandlungsschnittstelle von RetroArch, `gfx_vk.c` auf dessen Gerät) war per Build-Entscheidung nur für Android. Er wird jetzt auch für Linux und Windows gebaut (`X2_CORE_VULKAN`, an).
  - `gfx/vk_api.h`: Mit `X2_VK_LOAD` wird der Core mit `VK_NO_PROTOTYPES` kompiliert und holt alle 89 Einstiegspunkte, die er aufruft, über `vkGetInstanceProcAddr` von RetroArch (bei der Geräteerstellung und erneut in `context_reset` für eine frische Bibliotheksinstanz). Es wird keine Vulkan-Bibliothek gelinkt, daher lädt der Core auch dort, wo es keinen Vulkan-Treiber gibt. Header: die des Systems, sonst heruntergeladene Vulkan-Headers.
  - Der Linux-Core linkt libstdc++ statisch (glslang ist C++), um auf älteren Distributionen zu laden.
  - Hier für Windows cross-gebaut: Die DLL importiert keine Vulkan- oder C++-Runtime-DLL und exportiert nur `retro_*`. Die Cores für macOS und Android bauen unverändert. Noch nicht in RetroArch unter Linux oder Windows ausgeführt.

## 2026-12-11: Spiele starten ohne den Launcher; zwei Meldungen aus dem Code der Spiele beantwortet {#2026-12-11-games-start-without-the-launcher-two-reports-answered-from-the-games-code}

- **`x2-player "<game folder>"`** ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15), ein Arcade-Automat):
  - Ohne `--game-lib` liest der Player die `game.exe` des Ordners (Basis, Größe, Einstieg), öffnet die Bibliotheken in `work/games/*/lib/` des Launchers, bis eine passt, und wendet die `x2.env` dieses Spiels dort an. Die Zeilen der Datei überschreiben keine bereits gesetzten Variablen.
  - Der Launcher schreibt diese Datei bei jeder Änderung der Einstellungen und beim Start für ältere Einstellungen. Sie ist die Android-`x2.env` plus `X2_FULLSCREEN`.
  - Getestet mit KOF '98 UM und einer Bibliothek, die in einen Scratch-Datenordner gebaut wurde.
- **Info → Zum PATH hinzufügen** (`player_path.rs`):
  - macOS / Linux: ein markiertes Skript in `~/.local/bin`, dazu auf macOS eine markierte Zeile in `~/.zprofile`.
  - AppImage: Das Skript startet das AppImage mit `--x2-player`, und der Launcher führt seinen eigenen Player per exec aus.
  - Windows: das `bin` des Kits im Path des Benutzers, über PowerShell.
  - Ein Unit-Test mit einem Scratch-HOME deckt das Skript, die Profilzeile und das Unangetastetlassen fremder Dateien ab.
- **DIFFICULTY von KOF XII funktioniert** ([#17](https://github.com/PabloVSouza/typex2-recomp/issues/17)):
  - Sie liegt in einem Einstellungs-Singleton bei 0x6e7458 (+8: 0 EASY, 1 NORMAL, 2 HARD). Die Adresse ergab sich aus dem Vergleich von Speicherdumps von Starts mit und ohne gespeicherte Einstellung.
  - Der Arcade-Code setzt die CPU-Stufe auf `0.1 × (stage − 1) + 0.5 × difficulty`, begrenzt auf 0..1. Ein aufgezeichneter Kampf auf EASY las 0.0.
  - Die Einstellung übersteht SAVE & EXIT. Im „versus“-Modus liest das Spiel stattdessen +0x24.
- **Das Blut von Samurai Shodown EoD** ([#16](https://github.com/PabloVSouza/typex2-recomp/issues/16)): GAME SETTING wählt das Menü mit BLOOD nur, wenn `sv/CONFIG.BIN` geladen wurde (das Flag bei 0x18aa9b0, gesetzt vom Loader bei 0x41e0b8). Eine frische Installation zeigt es nach dem ersten SAVE & EXIT. Mit BLOOD ON zeichnet ein Kampf Blut.

## 2026-12-08: Die Treffersounds von KOF MI RA {#2026-12-08-kof-mi-ras-hit-sounds}

- **Einmal-Puffer spulen an ihrem Ende zurück.** Gemeldet als „einige Schlag-Soundeffekte stumm“
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)). Das Spiel dupliziert jeden
  Sound in einen Pool und spielt die Kopien erneut nur mit `Play` ab (6 Aufrufe von
  `SetCurrentPosition` in einem Kampf). `advance` (`dsound.c`) ließ einen nicht schleifenden
  Puffer, der bis zu seinem Ende gespielt hatte, mit dem Cursor dort stehen, sodass 70 von
  133 Wiedergaben in einem gescripteten Kampf am Ende begannen und sofort stoppten.
  DirectSound (und Wine) setzen den Cursor auf 0 zurück: Das geschieht jetzt auch hier; der
  Ton des Kampfes ist mit den zurückgekehrten Treffern im Schnitt 3.8 dB lauter.

## 2026-12-07: zwei Spieler an einer Tastatur {#2026-12-07-two-players-on-one-keyboard}

- **Tasten als Gamepads.** Die Tastatur des eigenständigen Players war fest belegt (Pfeile und
  Z X C V für Spieler 1, nur Start und Münze für Spieler 2). Die Tasten jedes Spielers stehen
  jetzt für ein Gamepad: Richtungen, Start, Münze und die zehn Tasten des Gamepads, die
  drücken, was die Gamepad-Belegung des Spiels angibt, sodass jedes Spiel seine Tasten
  bekommt und ein eigenes `X2_PAD` auch für die Tasten gilt. Die Tasten werden nach Position
  benannt, wie Browser sie benennen (KeyboardEvent.code), sodass der Tastatur-Abschnitt des
  Launchers sie beim Drücken erfasst und `X2_KEYS` mit den Abweichungen von den Standards
  speichert (`keymap_init`, `platform_sdl.c`).

## 2026-12-07: Auflösung, Seitenverhältnis und Anzeigemodus für jedes Spiel {#2026-12-07-resolution-aspect-ratio-and-display-mode-for-every-game}

- **SD-Modi.** Gewünscht für 4:3 auf einem CRT ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15)):
  KOF XII wählt 1280×720 oder 640×480 anhand eines Bytes der Infos des I/O-Boards
  (`0x6da3c4`), dieselbe Reihenfolge der Feature-Liste, die Samurai Shodown EoD umschaltet.
  `X2_HD=0` gilt jetzt für jedes Spiel; auf allen 14 ausgeführt, ergibt es 640×480 auch in
  SSF4 AE, beiden BlazBlue, KOF XII und Persona 4 Arena. SSF4 AE und BlazBlue CT legen ein
  4:3-Bild an (BlazBlue beschneidet die Seiten seiner Grafiken); KOF XII zeichnet sein
  16:9-Bild zwischen Balken, BlazBlue CS und Persona 4 Arena ein 5:3-Bild (wie ihr
  1280×768). `x2_picture_height` (`boot.c`) gibt jedem Frontend diesen Streifen und
  verallgemeinert damit den Zuschnitt von KOF XIII Climax.
- **Seitenverhältnis und Anzeigemodus.** `X2_ASPECT` (stretch, 4:3, 16:9) in
  `gfx_present_fit`, das sich die drei Renderer teilen; `X2_DISPLAY_MODE` schaltet die
  Anzeige im Vollbild um. Der Launcher zeigt die Auflösungen jedes Spiels (`games.rs`), der
  RetroArch-Core hat eine Option Resolution.

## 2026-12-06: Der Launcher liest die Ausgabe der Spiele unabhängig von ihrer Kodierung {#2026-12-06-the-launcher-reads-game-output-whatever-its-encoding}

- **Spiele froren ein, wenn sie aus dem Launcher gestartet wurden**, sobald sie eine Zeile
  ausgaben, die kein UTF-8 war: Der Launcher las ihre Ausgabe mit `lines()` von Rust, das bei
  ungültigem UTF-8 fehlschlägt, und `map_while(Ok)` beendete den Leser. Danach leerte niemand
  mehr die Pipe, sodass das Spiel bei einem späteren Schreibvorgang blockierte. KOF '98 UM gibt
  bei der Teamauswahl Shift-JIS aus und fror bei SAVE&EXIT in seinem Testmenü ein
  ([#14](https://github.com/PabloVSouza/typex2-recomp/issues/14)); aus einer Shell gestartet,
  passierte das nie. `output_lines` (`lib.rs`) ersetzt stattdessen ungültige Bytes, für das
  Spiel und für die Build-Tools.

## 2026-12-06: Der gestreamte Sound von Gouketsuji {#2026-12-06-gouketsujis-streamed-sound}

- **DirectSound-Puffer, deren Größe keine ganzen Frames umfasst,** spielen als Byte-Ring:
  Gouketsuji streamt Blöcke von 22050 Bytes in 16-Bit-Stereo-Puffer von 56447 Bytes, an
  Offsets modulo der Größe, sodass jeder Umlauf verschiebt, wo die Frames beginnen (dort um
  3 Bytes). Der Mixer verfolgt diese Phase und liest Frames über das Pufferende hinweg; an
  Frames ausgerichtete Lesezugriffe hatten die Musik nach dem ersten Umlauf in Rauschen
  verwandelt ([#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)). Puffer aus
  ganzen Frames (alle anderen Spiele) lesen genau wie zuvor.

## 2026-12-05: Volumentexturen {#2026-12-05-volume-textures}

- **Volumentexturen (3D)** in allen drei Renderern (GL `GL_TEXTURE_3D`, Metal
  `MTLTextureType3D`, Vulkan-3D-Images), D3D9- / D3D8-`CreateVolumeTexture` (LockBox,
  UnlockBox, GetLevelDesc) und `D3DXCreateVolumeTextureFromFileInMemoryEx` von D3DX.
  Uploads adressieren Schicht z von Level l als `z << 4 | l`, wie es Cube-Faces tun; das
  Frontend konvertiert Volumen nach BGRA8 (oder behält RGBA16F / RGBA32F), sodass die
  Renderer keine komprimierten oder 16-Bit-3D-Formate behandeln. Persona 4 Arena lädt eine
  (128×128×8 DXT1) für einige Stages und stürzte dort ohne sie ab
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).

## 2026-12-02: jedes Spiel auf macOS und Android von Hand getestet {#2026-12-02-every-game-tested-by-hand-on-macos-and-android}

- Der Maintainer hat jedes unterstützte Spiel auf macOS und in der Android-App gespielt,
  außer Samurai Shodown: Edge of Destiny (in Arbeit); die Dokumentation streicht die Hinweise
  „gescriptet“ und „noch nicht von Hand gespielt“. Die Status unter RetroArch sind unverändert.

## 2026-12-01: Persona 4 The Ultimate in Mayonaka Arena; XACT 3 {#2026-12-01-persona-4-the-ultimate-in-mayonaka-arena-xact-3}

- **XACT 3** (`hle/xact.c`): die Sound-Engine von Persona 4 Arena, über COM erstellt. Sie liest
  die globalen Einstellungen (Kategorien, Variablen), Soundbanks (einfache und komplexe Cues,
  Sounds, Tracks, Play-Wave-Events, Wave- und Sound-Variationen) und Wavebanks im Speicher
  (MS ADPCM und PCM) und mischt die Stimmen der Cues in die DirectSound-Ausgabe. Die Layouts
  folgen FACT von FAudio. Noch nicht: RPC-Kurven, DSP, Übergänge, Lautstärke- / Tonhöhen-Events,
  Benachrichtigungen, Streaming-Banks.
- **Persona 4 Arena** kommt über seinen Sound-Start und seinen NESiCAxLive-Boot hinaus und
  spielt seinen Attract-Modus offline („NESiCA can't be used“): Seine libnesys liest in jeder
  Antwort zuerst einen Status (1 = ok: Hello, globale IP, Netzwerkeinstellungen), nimmt einen
  `card_id`-Schlüssel als Karte (was zu MSXML 4 führt) und wartet nach dem Hello auf den
  Kartenzustand, Anfrage 0x2, beantwortet mit Antwort 0x106 (keine Karte). Münze und Start
  funktionieren, und die Charakterauswahl erscheint (Kader, Profile, Timer), sobald zwei
  weitere Anfragen beantwortet werden: Spielstart (0x4, Antwort 0x110) und das
  Einnahmenprotokoll (0x1d, Antwort 0x124, die die ersten 8 Bytes der Anfrage zurückgibt);
  ihre Szene wartet auf eine leere NESiCA-Aufgabenwarteschlange. `CreateFontA` erzeugt eine
  echte Schrift (es war ein Platzhalter-Handle, was `GetGlyphOutline` ohne Schrift und das
  Spiel mit einem `bad_alloc` zurückließ).
- **Kämpfe:** Die Charakterskripte sind TXAC-verschlüsselt, und dieser Dump hat keinen
  `TypeXmulti/txac`-Schlüssel (der Schlüssel von KOF XIII Climax öffnet sie nicht).
  TeknoParrot / OpenParrot und windowsarcadeloader führen die Service-Schlüssel pro Spiel in
  ihrem Quellcode; das Projekt speichert keine (Entscheidung des Maintainers): Der Launcher
  lädt den Quellcode von OpenParrot bei einem festgelegten Commit herunter, prüft den SHA-256
  des Schlüssels und schreibt ihn in den Spielordner (`keys.rs`). Damit laufen die Kämpfe mit
  HUD, Kommentar und Sound (bis zu 8 XACT-Stimmen). Sein Panel ist das von BlazBlue (A B C D
  auf SHOT1-4); Metal und GL zeichnen die Charakterauswahl gleich.

## 2026-11-30: Chaos Breaker {#2026-11-30-chaos-breaker}

- **Chaos Breaker** (Type X, 2004, `chaosbreaker`), das erste Spiel auf Taitos eigener
  Engine, läuft auf macOS: Attract-Modus, Münze / Start, How to Play, Charakter- und
  Reihenfolgeauswahl, Kämpfe mit funktionierender Eingabe, das Testmenü; Metal und GL
  zeichnen dieselben Frames. Es brauchte zwei Win32-Aufrufe (den Arbeitsbereich von
  `SystemParametersInfoA`, `SearchPathA`); Direct3D 8 läuft über D3D9 wie bei KOF MI
  Regulation A, und das I/O-Board ist JVS auf COM2.
- Sein Panel ist das von BlazBlue (A B C D auf SHOT1-4), daher kommt es zu dieser Familie in
  `padmap.c`, den Stick-Voreinstellungen des Cores und den Belegungen des Launchers. KOF '98
  UM FE, heute früher hinzugefügt, fehlte in der KOF-Stick-Voreinstellung des Cores.

## 2026-11-30: The King of Fighters '98 Ultimate Match Final Edition; BMP-Dateien in D3DX {#2026-11-30-the-king-of-fighters-98-ultimate-match-final-edition-bmp-files-in-d3dx}

- **KOF '98 UM Final Edition** (NESiCAxLive, `kof98umfe`) läuft: Attract-Modus, das
  Testmenü, die NESiCA-Abfrage, Modus- / Team- / Reihenfolgeauswahl und Kämpfe auf macOS
  (Metal und GL) sowie ein gescripteter Kampf mit 60 fps in der Android-App (Vulkan, etwa
  3 ms Spielarbeit pro Frame). Es ist wie KOF 2002 UM aufgebaut und brauchte keine neue
  I/O: das FAST-I/O-Board (`iDmacDrv32.dll`) für die Steuerung, den NESiCA-Kartenleser auf
  COM2, den nesys-Pipe-Client. Sein japanischer Text brauchte die Codepage 932, wie die
  anderen NESiCAxLive-Spiele.
- **BMP-Dateien in D3DX** (`image.c`: unkomprimiert 8, 24 und 32 Bit). Der Attract-Modus
  stürzte nach etwa zweieinhalb Minuten bei einem Aufruf über die Adresse 0x410 ab: Das Spiel
  lädt seine Logo-Bildschirme aus 24-Bit-BMPs mit `D3DXCreateTextureFromFileExA` und fügt
  jedes Ergebnis ungeprüft einer Liste hinzu, aus einer nicht initialisierten Variable. Die
  fehlgeschlagenen Ladevorgänge hinterließen dort einen veralteten Zeiger, eine
  Palettentextur, die das Spiel später wieder freigab. KOF 2002 UM lädt dieselben Dateien und
  hatte denselben Absturz im Attract-Modus (jetzt behoben); KOF MI Regulation A, das andere
  Spiel mit BMP-Namen, lädt sie selbst (Frames unverändert).
- Unterwegs gefunden: `X2_SHOT` lässt das Spiel nach dem letzten Frame weiterlaufen, sofern
  nicht `X2_SHOT_EXIT=1` gesetzt ist, und ein mit SIGTERM gestoppter Lauf loggt
  `ExitProcess(0)`; beides bedeutet nicht, dass das Spiel sich beendet.

## 2026-11-26: Leere Textur-Slots lesen sich als transparentes Schwarz (die Stage von Bang in BlazBlue CT) {#2026-11-26-empty-texture-slots-read-transparent-black-blazblue-cts-bang-stage}

- **Schwarze Formen auf der Stage von Bang** (Issue #7): Der Tempel, die Pfosten und Ketten
  im Vordergrund und die Zahnräder erschienen auf jedem Renderer als schwarze Silhouetten.
  Ihr Pixel-Shader sampelt ein Overlay in Sampler 0 (zweite Texturkoordinaten) und die
  Diffuse-Textur in Sampler 1 und verwendet das Overlay nur dort, wo sein Alpha über 0
  liegt. Das Spiel lässt Sampler 0 bei diesen Meshes leer; unser Platzhalter für einen
  leeren Slot war opakes Schwarz, sodass das Overlay die Farbe zu Schwarz multiplizierte. Der
  Platzhalter ist jetzt (0, 0, 0, 0) in GL, Metal und Vulkan, was der Automat offenbar
  zurückgibt. Attract-Modus-Aufnahmen jedes Spiels zeigen keine Änderung über das Timing von
  Lauf zu Lauf hinaus (der alte Build, neu gebaut, weicht genauso stark von sich selbst ab).
- `X2_DRAWLOG_PX=x,y` wählt das Pixel, das das GL-Draw-Log nach jedem Draw meldet.

## 2026-11-26: Thread-IDs, bevor der Thread läuft; der Core gibt in einem eigenen Thread wieder (Gouketsuji mit 60 fps in RetroArch) {#2026-11-26-thread-ids-before-the-thread-runs-the-core-replays-on-its-own-thread-gouketsuji-60-fps-in-retroarch}

- **Der Boot-Hänger von KOF 2002 UM** bei der Server-Authentifizierung (etwa 1 Boot von 8):
  libnesys startet seine Pipe-Threads mit `_beginthreadex(..., &entry->id)`, und jeder
  Thread sucht sich per `GetCurrentThreadId` in dieser Tabelle. `CreateThread` schrieb
  `*lpThreadId` erst nach dem Start des Threads, sodass ein Thread, der zuerst lief, sich
  nicht fand und sich beendete. `CreateThread` und das HLE-`_beginthreadex` erstellen den
  Thread jetzt suspendiert, schreiben die ID und setzen ihn dann fort. 16 von 16 Boots kamen
  durch; der Attract-Modus jedes Spiels wurde geprüft.
- **Gouketsuji in RetroArch: 60 fps** (vorher etwa 46 in Kämpfen). Drei Grenzen
  addierten sich:
  - **Wiedergabe in `retro_run`.** Der Core gab die Frames des Spiels im Thread von RetroArch
    wieder, hintereinander mit dessen VSync-Warten in `video_cb` und dessen
    Audio-Synchronisation (4-6 ms Wiedergabe + 4-8 + 4-6 ms). Der Vulkan-Core gibt jetzt in
    einem eigenen Thread wieder (`X2_REPLAY_THREAD=0` für den alten Weg); `retro_run` nimmt
    pro Aufruf einen wiedergegebenen Frame und kopiert ihn unter einer Sperre heraus, die
    er mit der Wiedergabe teilt. Zwei Fallstricke unterwegs: Die Uhr des Guests zählte
    wiedergegebene Frames, die der Thread sofort wiedergibt, sodass der Guest mit doppelter
    Geschwindigkeit lief (sie zählt jetzt Frames, die an das Frontend übergeben werden,
    `gfx_clock_count_shown`); und alle wiedergegebenen Frames auf einmal zu nehmen oder
    einen pro Aufruf von `gfx_vk_run_frames` zu zählen, wenn er zwei wiedergibt, verlor den
    Vorsprung von einem Frame und fiel in den Gleichschritt zurück (30 fps).
  - **GPU.** Etwa 146 Render-Target-Wechsel pro Frame (Sprites, die in einem
    2048x1024-Target in der Auflösung des Spiels aufgebaut und dann in den Backbuffer
    kopiert werden): 15 ms GPU bei 2x, zu viel neben dem eigenen Zeichnen von RetroArch. 2x
    bringt hier keine Details, daher ist der Backbuffer für dieses Spiel standardmäßig 1x
    (7-11 ms). Ein kleinerer Renderbereich verkürzte die Backbuffer-Passes auf dem Mali von
    6.2 auf 3.8 ms, aber nicht die 2048x1024-Passes (nicht weiterverfolgt).
  - **Der Frame-Limiter des Spiels** (15.78 ms nach dem vorherigen Frame) schlug gegen die
    Uhr von RetroArch: im Core abgeschaltet (`X2_LIMITER=1` behält ihn); mit ihm liefen
    Kämpfe selbst mit dem Wiedergabe-Thread mit 18-24 ms pro Frame.
  - SSF4 in RetroArch: derselbe Anteil verspäteter Frames mit und ohne den Thread (je zwei
    Läufe); Reset, Schließen und Spielwechsel auf dem Tablet geprüft.

## 2026-11-26: 0.7.0; Shift-JIS für die NESiCAxLive-Spiele {#2026-11-26-070-shift-jis-for-the-nesicaxlive-games}

- **Codepage 932** für KOF 2002 UM und Gouketsuji (`cp932.c`, eine Tabelle, einmalig aus
  dem iconv des Hosts erzeugt): `GetACP`, `GetCPInfo`, `IsDBCSLeadByte`, beide
  Konvertierungen, `GetGlyphOutlineA` sowie `DrawTextA` und Schriftnamen von D3DX. Der
  Boot-Bildschirm von KOF 2002 UM ist korrekt lesbar; er zeigt, dass die exklusive Steuerung
  von NESiCA fehlgeschlagen ist, weil der Client keine Karte meldet (eine Karten-ID würde zu
  MSXML 4 führen).
- **Schriftstärke Black auf Android**: Gouketsuji fordert die Stärke 900 an; das
  synthetische Fett dafür verbreitert Striche um em / 9 (vorher em / 14).
- **RetroArch läuft** auf dem Tablet: KOF 2002 UM kämpft mit 60 fps (1.9 ms Spielarbeit pro
  Frame). Gouketsuji läuft mit 40-58 fps: Es wartet nach jedem Present auf seinen eigenen
  Timer, hintereinander mit der Uhr von RetroArch. Zwei Frames im Flug und überhaupt kein
  Warten auf den Frame waren beide schlechter (Wiedergabe der wartenden Frames); auf nach dem
  Release verschoben.
- 0.7.0 veröffentlicht: KOF 2002 UM, Gouketsuji, die Einstellungen und das Touch-Pad des
  Cores, die Korrektur der Vulkan-Barriere, 16-Bit-Texturen in OpenGL ES.

## 2026-11-25: Belegungen der Touch-Tasten; der RetroArch-Core bekommt jede Einstellung, pro Spiel; 16-Bit-Texturen in OpenGL ES {#2026-11-25-touch-button-layouts-the-retroarch-core-gets-every-setting-per-game-opengl-es-16-bit-textures}

- **Touch-Tasten** (eigenständig und App): die Belegung dieses Projekts, Neo Geo (A B C D
  in einer Reihe) oder ein eigenes Pad aus zwei Reihen zu je vier (`X2_TOUCH_BUTTONS`, die
  Spieleinstellungen des Launchers). Die Tasten rückten näher an den Bildschirmrand, COIN
  / START unten in die Mitte (nach oben, wenn drei oder vier Spalten keinen Platz lassen).
- **Die Overlays werden geteilt** (`overlay.c`): Der FPS-Zähler und das Touch-Pad
  verließen `platform_sdl.c` unverändert (die GL-Frames der eigenständigen Version sind
  bytegleich), sodass auch der Core sie zeichnet: mit GL in den Framebuffer von RetroArch,
  und mit Vulkan, indem er sein Ausgabebild zeichnet, statt es zu kopieren, wenn Overlays
  anstehen (`gfx_vk_output`). Der Pointer von RetroArch nummeriert Berührungen nach
  Reihenfolge, daher wird jede dem nächstgelegenen Finger des vorherigen Frames zugeordnet.
- **Bis an die Bildschirmränder.** RetroArch versieht das Bild des Cores mit
  Letterboxing, sodass ins Bild gezeichnete Overlays an dessen Rändern endeten. Solange das
  Touch-Pad oder der FPS-Zähler angezeigt wird, nimmt das Bild des Cores die Form des
  Displays an (per JNI von Android erfragt: `getRealMetrics`, einmal pro Sekunde wegen der
  Drehung), das Bild darin zentriert oder im Hochformat oben mit dem Pad darunter.
- **Core-Optionen** enthalten jede Einstellung der Spielseite der App. Pro Spiel ohne
  „Save Game Options“ von RetroArch: Der Core führt `<saves>/typex2/<game>.opt`, schreibt
  seine Werte beim Spielstart ins Menü (`RETRO_ENVIRONMENT_SET_VARIABLE`) und speichert
  jede Änderung. Nur die eigenen Touch-Plätze des aktuellen Spiels werden aufgeführt (acht
  pro Tastenfamilie, mit den Namen des Spiels beschriftet). `x2.env` behält die
  Debugging-Switches; die Einstellungen des Cores haben Vorrang (`x2_env_override`,
  nachdem `x2_boot` `x2.env` erneut gelesen hat).
- **OpenGL ES zeichnete die Sprites von KOF '98 UM schwarz.** Seine Paletten sind
  A1R5G5B5-Texturen, hochgeladen als `GL_BGRA` + `GL_UNSIGNED_SHORT_1_5_5_5_REV`, was
  OpenGL ES 3 ablehnt; die Palette blieb leer. Sie (und A4R4G4B4) werden jetzt beim Upload
  nach `5_5_5_1` / `4_4_4_4` konvertiert. Gefunden durch Dumpen der Palettentextur
  (`X2_DUMPTEX`) auf dem Tablet und auf dem Mac.
- `retro_host` bekam Core-Optionen (`--option`, `--option-at`) und Berührungen
  (`--touch`), um das ohne RetroArch zu testen.

## 2026-11-25: The King of Fighters 2002 Unlimited Match {#2026-11-25-the-king-of-fighters-2002-unlimited-match}

- **Zweites NESiCAxLive-Spiel am selben Tag**, ein Dump im TeknoParrot-Format
  ([Seite](Game-KOF-2002-UM.md)). Nach 24 fehlenden Imports (OLE Automation,
  ANSI-GDI-Schriften, Named Pipes, das Debug-D3DX) startete es nicht ohne den
  NESiCAxLive-Client: Es versucht jede Sekunde erneut die Pipe `\\.\pipe\nesys_games`.
- **Der Client** (`hle/nesys.c`): eine Pipe, deren überlappende Lesevorgänge ausstehend
  bleiben, bis eine Antwort existiert. Die Anfragen der Boot-Sequenz und die Antworten,
  auf die sie warten, stammen aus dem eigenen Code des Spiels: Sein Antwort-Parser ordnet
  Antworttypen Events zu, jeder Boot-Zustand markiert das Event, auf das er wartet, und
  ruft einen Sender auf, der die Anfragenummer schickt. Leere Nutzdaten genügen (das Spiel
  markiert diese Events als erledigt, egal was sie enthalten); eine leere `card_id` hält es
  von seinen MSXML-4-Anfragen fern.
- **Unterwegs:** Die iDmacDrv32-Funktionen sind cdecl (das stdcall-Aufräumen der HLE
  beschädigte ein gesichertes `this`); Wartevorgänge auf Nicht-Objekte schlagen wie unter
  Windows sofort fehl; eine leere Glyphe hat 0 Bytes, nicht `GDI_ERROR` (was zu einem
  4-GB-`new` und `std::bad_alloc` wurde; `RaiseException` nennt jetzt den C++-Typ und die
  Aufrufkette des Guests); der NESiCA-Kartenleser auf JVS (`0x26`, `0x61`, `0x62`); seine
  A B C D auf Automaten-SHOT1-4 (`kof_button` in `padmap.c`).
- Metal- und GL-Frames identisch; die anderen zehn Spiele unverändert. Auf dem Tablet: ein
  gescripteter Kampf mit 60 fps bei etwa 1.3 ms Spielarbeit pro Frame.

## 2026-11-25: Gouketsuji Ichizoku Matsuri Senzo Kuyou; Write-after-Write-Barrieren in Vulkan {#2026-11-25-gouketsuji-ichizoku-matsuri-senzo-kuyou-vulkan-write-after-write-barriers}

- **Neues Spiel** (auf Discord gewünscht), der NESiCAxLive-Build (Version 1.0.1,
  2011/12/1). Vom ersten Start bis zu Kämpfen an einem Tag; Details auf
  [seiner Seite](Game-Gouketsuji-Matsuri.md):
  - 18 fehlende Imports (Datei-, Registry- und ini-Aufrufe mit Wide Characters, File
    Mappings, `d3dx9_39.dll`), dann das I/O-Board `iDmacDrv32.dll` von Taito, als Register
    gelesen (`hle/idmac.c`): Beide Knoten müssen als verbunden gelesen werden, sonst zeigt
    das Spiel FAST IO INITIALIZE ERROR; ein Knoten pro Spieler.
  - Sein Task-System verlässt Tasks mit `longjmp`. Der Lifter paart jeden Aufruf von
    `_setjmp3` von MSVC mit einem `setjmp` auf dem Host; der Dispatcher setzt dort fort,
    wenn der Guest zurückspringt.
  - Alles wird mit `ID3DXSprite` gezeichnet, das Testmenü mit `ID3DXFont`: Beide sind jetzt
    echt (`hle/d3dx_sprite.c`, `hle/d3dx_font.c`).
  - Der Eröffnungsfilm: Der Sample Grabber meldete das 1280×720-YV12 von KOF XII, egal was
    angefordert wurde (das Spiel kopierte 720 Zeilen in seine 480-Zeilen-Textur, gefunden
    mit einem Watchpoint auf Schreibzugriffe), und `WaitForCompletion` meldete sofort
    „fertig“.
  - Metal- und GL-Frames sind bytegleich; die Attract-Modi der anderen neun Spiele
    unverändert. Auf dem Tablet: gescriptete Kämpfe mit 60 fps in der App.
- **Vulkan-Validierung (#7):** `X2_VK_VALIDATE=1` führt die Schicht von Khronos mit
  Synchronisationsprüfungen aus. Auf dem Tablet (die Debug-App mit der Schicht in ihrem
  Datenordner) zeigte BlazBlue CT WRITE_AFTER_WRITE: Ein `StretchRect` in ein Target, das
  noch in `TRANSFER_DST` war, und aufeinanderfolgende Textur-Uploads bekamen keine
  Barriere, da `transition()` nichts aufzeichnet, wenn sich das Layout nicht ändert.
  `to_transfer_dst()` fügt die Write-to-Write-Barriere hinzu; die Schicht schweigt jetzt
  über einen ganzen Kampf, und CT hält weiterhin 60 fps ohne verspätete Frames. Der
  Desktop-Treiber von NVIDIA hat diese Schreibvorgänge womöglich in falscher Reihenfolge
  ausgeführt.
- **Android-Pakete enthalten die Runtime:** Eine Korrektur der Runtime erfordert, dass die
  Pakete neu gebaut und übertragen werden; nur die App (`x2app`) neu zu bauen, ändert nur
  den Launcher.

## 2026-11-23: Freigegebene Texturen geben ihre Level frei (Absturz von BlazBlue CT) {#2026-11-23-released-textures-free-their-levels-blazblue-ct-crash}

- **Meldung (#6, Windows):** BlazBlue CT stürzte nach etwa 11.000 Frames ab:
  `vm_alloc(00000000, 100020, heap-large) failed`, dann ein Host-Fehler auf dem NULL, das
  das Spiel zurückbekam.
- **Auf macOS reproduziert:** Der belegte Guest-Speicher wuchs pro Attract-Modus-Kampf um
  etwa 300 MiB (1.25 GB bis Frame 27.000; der Guest hat 2 GB). Die lebenden großen Blöcke
  kamen paarweise von einem Loader (`0x415750`): eine Textur und ihre Staging-Kopie im
  Systemspeicher, gefüllt und mit `UpdateTexture` kopiert.
- **Ursache:** Die Level-Surfaces einer Textur sind COM-Objekte, die eine Referenz von der
  Textur und ihre Pixel im Guest-Speicher halten. Das Freigeben der Textur gab die Textur
  frei, ließ diese Referenz aber nie los, sodass jedes Level am Leben blieb. Jedes Spiel
  hatte dieses Leck; CT lädt die Texturen jedes Kampfes neu.
- **Korrektur:** Das Zerstören einer Textur (oder Cube-Textur) gibt ihre Level frei
  (`x2_com_release`), und ein Level gibt seine Pixel frei, wenn seine letzte Referenz
  wegfällt. Ein Level, das das Spiel noch hält (`GetSurfaceLevel`), lebt weiter. Wenn
  Speicherstände verwendet werden, bleibt die Textur wie bisher erhalten und gibt ihre
  Level frei, wenn sie die Keep-Liste verlässt. CT pendelt sich jetzt über 30.000 Frames
  bei etwa 400 MiB ein.

## 2026-11-19: RetroArch-Eingaben auf Android, der Text von SSF4 unter Vulkan {#2026-11-19-retroarch-input-on-android-ssf4s-text-on-vulkan}

- MP+MK (Focus Attack) schlug in RetroArch mit einem Arcade-Stick fehl: Der Stick meldet
  beide Tasten in einem evdev-Report, aber Android reicht RetroArch ein Tastenereignis nach
  dem anderen, und mit Input Block Timeout 0 kommt das zweite 16-31 ms später. 2 ms beheben
  es (eine RetroArch-Einstellung, dokumentiert). `X2_PADLOG` im Vergleich mit
  `getevent -lt` zeigte es; es loggt jetzt auch Richtungen, was zeigte, dass verfehlte
  Super-Bewegungen vom Stick kamen, nicht vom Frontend.
- Verirrte Markierungen um den kleinen Text von SSF4 unter Vulkan: Der Glyphen-Cache wird
  Buchstabe für Buchstabe gefüllt, und ein neues Vulkan-Image enthält, was eine
  freigegebene Textur in seinem Speicher hinterlassen hat (GL und Metal geben genullten
  Speicher aus). Eine Textur, deren erster Upload partiell ist, wird jetzt zuerst
  gelöscht. `X2_DXT_CHECK=1` (GPU-DXT-Dekodierung, zurückgelesen und mit dem CPU-Decoder
  verglichen) schloss unterwegs den Decoder aus.

## 2026-11-18: Samurai Shodown: Edge of Destiny mit 60 fps auf Android (SD-Modus) {#2026-11-18-samurai-shodown-edge-of-destiny-at-60-fps-on-android-sd-mode}

- Der HD-Schalter war nicht Bit 0 des Systemschalters: `main` prüft Bit 0 des ersten
  Funktionscodes in der Feature-Liste des I/O-Boards (Schaltereingänge, 0x01, also HD,
  sobald das Board antwortet). Werden die Münzeingänge zuerst aufgeführt, ergibt sich der
  SD-Modus, 640×480: etwa 11 ms GPU-Zeit pro Kampf-Frame auf dem Tablet gegenüber 16.5 ms
  in HD, sodass Kämpfe 60 fps halten. SD ist der Android-Standard; `X2_HD` entscheidet.
- Das Vulkan-Present löschte das Swapchain-Image und blittete das Spielbild hinein. Auf dem
  Mali-G57 hinterließ das einen Block Datenmüll in der Bildschirmkachel, wo ein 4:3-Bild
  endet, und Bildschirmaufnahmen der Filme zeigten einzelne Frames mit den Overlays über
  einem schwarzen Bild (Löschen ohne Blit). Das Present ist jetzt ein einziger Render-Pass:
  Löschen, das Bild als Quad, Overlays.

## 2026-11-18: Samurai Shodown: Edge of Destiny auf Android, im Launcher {#2026-11-18-samurai-shodown-edge-of-destiny-on-android-in-the-launcher}

- **Launcher:** Das Spiel wird aufgeführt (Image-Größe 0x3344000, Einstieg 0x4d9fa0;
  `launcher.exe` hat dieselbe Identität, `game.exe` wird zuerst gefunden) mit einer
  Voreinstellung für 8-Tasten-Sticks.
- **Tasten:** Der INPUT TEST des Testmenüs zeigt A B C R auf Automaten-SHOT1-4, das Panel
  von BlazBlue: dieselbe Standard-Gamepad-Belegung, R an der Stelle von D.
- **Vulkan-Shadow-Maps:** Pixel-2D-Sampler, die nur über `x2_t2d` / `x2_t2dp` gelesen
  werden (`Sm3Info.samplers_shadow`), sind `sampler2DShadow` in der Variante
  `X2_SHADOW<n>` (Bits 1-16 des Varianten-Schlüssels des Pixel-Shaders), gesampelt mit
  einem Compare-Sampler (linear, wenn die Tiefenformate filtern). Metal verwendet dieselbe
  Maske: Ein Sampler, der auch mit einem expliziten LOD gelesen wird, wird nie zu einem
  depth2d. Jeder gedumpte Shader kompiliert mit glslang mit und ohne die Shadow-Defines.
- **Rand der Shadow-Map:** Das Spiel setzt den Rand auf die Bits von 1.0f (0x3f800000),
  „außerhalb der Map beleuchtet“; als Farbe gelesen war er transparentes Schwarz, Tiefe 0,
  sodass der Boden außerhalb eines Quadrats um die Kämpfer im Schatten lag.
  Compare-Sampler nehmen den Rotkanal des Rands (die Tiefe).
- **Android:** läuft auf dem Vulkan des Testtablets mit 60 Spiel-fps, aber die GPU braucht
  etwa 16.5 ms pro Kampf-Frame (die Szene in 1152×648, ~9 ms), sodass die Anzeige Frames
  auslässt.

## 2026-11-17: Die Kämpfe von Samurai Shodown: Edge of Destiny werden gerendert {#2026-11-17-samurai-shodown-edge-of-destinys-fights-render}

- **Stages:** Sie sind `.X`-Meshes, gezeichnet mit `ID3DXMesh::DrawSubset`, dessen Aufruf
  von `SetStreamSource` ein Argument zu wenig übergab: Der Stride war Datenmüll, und jedes
  Dreieck fiel in sich zusammen. Die Guest-Aufrufe des Mesh-Codes zählen jetzt ihre
  Argumente.
- **Kämpfer:** schwarze Silhouetten. Ihr Shader fügt ein Punktlicht hinzu, dessen
  1/Reichweite-Konstante unendlich ist, wenn es keines gibt; `cmp` von D3D9 wählt die
  andere Seite, aber die Übersetzung mischte beide, und inf × 0 ergab NaN. `cmp` / `cnd`
  sind jetzt Auswahlen (`mix` mit einem booleschen Vektor; eine MSL-Überladung), und
  `pow(0, 0)` ist 1 wie auf D3D9-Hardware. 136 der 774 gedumpten Shader ändern sich; alle
  kompilieren (Metal, glslang für Vulkan).
- **Effekt-State:** `Begin` ohne `D3DXFX_DONOTSAVESTATE` merkt sich jeden Geräte-State,
  den ein Pass ändert, `End` stellt ihn wieder her, wie D3DX es tut.
- Der Attract-Modus jedes anderen Spiels erneut geprüft.

## 2026-11-17: Samurai Shodown: Edge of Destiny bootet {#2026-11-17-samurai-shodown-edge-of-destiny-boots}

- **Neues Spiel:** `games/sse`, aus `game.exe`. Attract-Modus, Filme, Münze,
  Charakterauswahl, Story-Bildschirme und Kämpfe laufen auf macOS mit 60 fps.
- **HD-Modus:** Bit 0 des Systemschalters des I/O-Boards wählt beim Start den HD-Monitor
  (1280×720). Bei den kursierenden Kopien der `game.exe` sind der JVS-Startaufruf und sein
  Warten per NOP entfernt, sodass die Schalter vor jeder Abfrage gelesen wurden; ein
  `kPatches`-Eintrag stellt sie wieder her, und das emulierte Board setzt das Bit für
  dieses Spiel. 1280×720 gehört jetzt zu den Anzeigemodi.
- **D3DX-Meshes:** ein Leser für binäre `.X`-Dateien und `ID3DXMesh`
  (`hle/d3dx_mesh.c`); 38 Meshes laden beim Start.
- **Korrekturen, die auch andere Spiele betreffen:** `PrimitiveMiscCaps` behauptet nicht
  mehr `NULLREFERENCE` (Enumerationen im DXUT-Stil verwarfen das Gerät); REF- und
  SW-Geräte sind nicht verfügbar; `joyGetNumDevs` gibt wie unter Windows 16 zurück;
  `IDirectSoundNotify` teilt den Referenzzähler seines Puffers (die erneute Abfrage des
  Spiels lieferte ein freigegebenes Objekt, was in eine Textur hinein abstürzte);
  Swapchains des Geräts. Der Attract-Modus jedes anderen Spiels geprüft; die GLSL-, ESSL-
  und Vulkan-Ausgabe des Shader-Übersetzers ist bei allen 774 gedumpten Shadern
  bytegleich, MSL kompiliert.
- **Shadow-Maps (Metal):** Eine Tiefentextur auf einem 2D-Sampler wird gelesen, wie es
  NVIDIA-Hardware tut, als gefilterter Vergleich von z (z/w) mit der gespeicherten Tiefe:
  eine `depth2d`-Shader-Variante und ein Compare-Sampler.
- **Offen:** Der 3D-Haupt-Pass des Kampfes ist fast schwarz (Vertexfarben und Konstanten
  sehen vernünftig aus; die Ursache muss noch gefunden werden).

## 2026-11-17: Speicherstände in RetroArch auf Android getestet {#2026-11-17-save-states-tested-in-retroarch-on-android}

- **Getestet** auf dem Tablet, der Attract-Kampf von BlazBlue CT: Speichern 343-370 MB,
  Pause etwa 20 ms, Kopieren 230-270 ms; Laden mit 17 ms Pause, Wiederherstellen 190 ms.
- **Laden stillschweigend abgelehnt:** RetroArch serialisiert direkt vor jedem Laden eine
  Sicherung für „Undo Load State“, und der Core lehnte jede zweite Operation innerhalb von
  0.5 s ab (gedacht für Rewind und Run-Ahead). Jetzt wird nur eine dritte innerhalb von 1 s
  abgelehnt, mit einer Meldung.
- **Eine Sekunde Pause nach Filmen:** Der DirectShow-Feeder-Thread überlebt den Film und
  hatte keinen Haltepunkt, sodass jeder Speicherstand auf den Fallback von 1 s wartete. Er
  hält jetzt in seinem 33-ms-Sleep an. Ein langsamer Halt loggt den Thread, der ihn
  aufgehalten hat.
- RetroArch komprimiert die Datei nach dem Speichern (etwa 20 s für 343 MB auf dem
  Tablet); Load State tut bis dahin nichts.

## 2026-11-16: Link-Time-Optimierung; KOF XIII Climax hält 60 fps auf Android {#2026-11-16-link-time-optimisation-kof-xiii-climax-holds-60-fps-on-android}

- **Gefunden:** `X2_PROF` auf dem Tablet, Climax-Kampf auf der Stage mit dem japanischen Tempel. 9 % des Spiel-Threads waren `f_0046c970`, `return this->field0`. Das Spiel wurde ohne Optimierung gebaut, also bestehen seine heißen Pfade aus Aufrufen einzeiliger Getter. Jeder Aufruf sichert alle Register in `X2Cpu` und lädt sie neu, und die generierten Dateien sind getrennte C-Dateien, also wurde nichts geinlinet.
- **ThinLTO** (`X2_GEN_LTO`, auf Android Standard) inlinet über sie hinweg. Der partielle Link pro Spiel im libretro-Core (`ld.lld -r`) erledigt das LTO.
  - Spiel-Thread auf denselben Stages: Straße 15,3 → 12,7-13,9 ms, Nachtmarkt ~17,5 → 10,8-13,0 ms. Jede getestete Stage liegt bei 10,8-13,2 ms mit unter 1 verspäteten Frame pro 120.
  - SSF4 liegt etwa 1,5 ms tiefer; die anderen Spiele sind unverändert oder schneller (in Kämpfen auf dem Tablet geprüft).
  - Acht LTO-Links gleichzeitig ließen einen Mac mit 18 GB über eine Stunde lang swappen, daher laufen sie einzeln in einem Ninja-Job-Pool. Ein vollständiger Android-Build dauert etwa 13 Minuten.
- **Indirekte Aufrufe:** `x2_lookup` plus `run` waren die nächsten ~8 %.
  - Stellen mit indirekten Aufrufen merken sich jetzt ihr letztes rekompiliertes Ziel (`X2_ICALL`: Adresse und Offset in einem 64-Bit-Wort).
  - Die meisten Lookups waren Importe, in Climax etwa eine Million Aufrufe pro Sekunde (`InterlockedExchangeAdd`, `D3DXVec4Transform`, D3D9-Methoden). Sie werden jetzt verteilt, bevor die Tabelle durchsucht wird, und `x2_lookup` verschwand aus dem Profil.
- **Die verbleibenden verspäteten Frames von SSF4** (1-7 pro 120 auf dem Tablet), mit dem neuen `X2_PROF_SLOW=18`:
  - In diesen Frames von 18-42 ms wartet der Spiel-Thread, statt zu arbeiten: in seiner `Sleep(0)`-Schleife (`f_00743180`), in Present auf den Renderer und auf einen kritischen Abschnitt.
  - Sein Audiomixer (TIME_CRITICAL) teilt die zwei schnellen Kerne mit dem Spiel- und dem Render-Thread. Ihn davon wegzunehmen (`X2_PRIO=0`) verdoppelte die langsamen Frames (146 gegen 63, 93 gegen 44 pro Lauf), also bleibt er.
  - Dort ist nichts Günstiges mehr zu holen.
- **Speicherstände:** Ein umkämpftes `EnterCriticalSection` zeichnete jedes Mal seine Aufrufkette auf. Jetzt tut es das nur, wenn in einem Lauf Speicherstände benutzt werden.

## 2026-11-16: Speicherstände {#2026-11-16-save-states}

- **Methode** (`savestate.c`, [Architektur](Architecture.md#save-states)): Jeder Gast-Thread hält an einem reproduzierbaren Punkt an.
  - Der Thread, der präsentiert, hält in Present an; die anderen halten dort an, wo sie warten, sobald er angehalten hat.
  - Dann werden Gastspeicher, die Register der Threads und der Zustand der Runtime gesichert oder wiederhergestellt.
  - Der Host-Stack eines Threads (ein C-Frame pro Gastfunktion) lässt sich nicht sichern. Ein Laden verlangt daher in jedem Thread dieselbe Kette von Rücksprungadressen des generierten Codes: denselben Bildschirm.
  - Host-Objekte (Texturen, Sound-Puffer) gehören zum Lauf. Solche, die nach einem Speicherstand freigegeben werden, bleiben als Zombies erhalten, damit ein Laden sie wiederbeleben kann.
- **Unterwegs gefunden:**
  - KOF XII erzeugt und löscht in Kämpfen etwa 6 Texturen pro Sekunde.
  - KOF XIII und Climax öffnen Dateien und starten Loader-Threads am Ende einer Runde, daher werden Dateien und Sync-Objekte über Pfad und Offset wiederhergestellt.
  - Der Multimedia-Timer-Thread von SSF4 wartet in einer Host-Schleife, die einen Haltepunkt brauchte.
  - KOF '98 UM präsentiert innerhalb eines kritischen Abschnitts und braucht für den Frame den Tick seines Timer-Threads. Daher hält der präsentierende Thread zuerst an und darf Abschnitte halten; Threads, die an einem Abschnitt blockiert sind, zählen als angehalten.
- **Ergebnis:** In geskripteten Kämpfen funktionieren Speichern und Laden in allen acht Spielen:
  - Speicherstände belegen 55 MB (KOF '98 UM) bis 540 MB (BlazBlue CT);
  - Speichern dauert 50-250 ms und Laden 30-300 ms;
  - RetroArchs Weg über `retro_serialize` wurde mit `retro_host --state` geprüft.

## 2026-11-16: KOF XIII startet auf Englisch {#2026-11-16-kof-xiii-starts-in-english}

- **Gefunden:** Die Sprache ist eine Betreibereinstellung, die die Lua-Skripte über `OwnerSettingLanguage` (`0x49afa0`) lesen: eine statische Variable bei `0x77503c`, gesetzt von der Standardwert-Routine `0x43faf0` (0 Japanisch, 1 English(US)), bevor die gespeicherten Einstellungen darüber gelesen werden.
- **Lösung:** Ein Byte-Patch im Lifter macht aus dem Nullschreiben des Standardwerts `mov [0x77503c], ecx` (1); das benachbarte Nullschreiben, das er ersetzt, schrieb BSS, das vorher niemand berührt. Ein frischer Start (ohne `sv/`) zeigt LANGUAGE: ENGLISH im Testmenü und "INSERT COIN" im Attract-Modus, wo der ungepatchte Build "0 CREDIT(S)" zeigte. Das Muster passt nur auf XIII (nicht auf Climax oder XII).

## 2026-11-16: Der Launcher ist die Android-App; Spielpakete {#2026-11-16-the-launcher-is-the-android-app-game-packs}

- **Was:** Die Android-App ist der mit Tauri gebaute Launcher (`launcher/src-tauri/gen/android`, Paket `com.typex2.recomp`, Debug-Builds `.dev`). Die Activity von SDL führt Spiele in einem `:game`-Prozess mit `libmain.so` und `libSDL3.so` aus dem neuen spielelosen Target `x2app` aus. Die App enthält keinen Spielcode: `libmain` lädt `files/packs/x2-<size>-<entry>.so`, benannt nach der PE-Identität des Spiels, gebaut vom Target `packs` (dem Export "Spielpakete für die Android-App" des Launchers) und per An Gerät senden nach `TypeX2/packs` im gemeinsamen Speicher geschoben (nicht `Android/data/<app>`: Ein Ordner, den adb dort vor dem ersten Start der App anlegt, ist für die App unlesbar, und Dateimanager können ihn nicht öffnen), von wo die App es in ihren privaten Speicher verschiebt. Die alte All-in-one-APK (Paketierung über `tools/android`, ein Java-Einstellungsbildschirm, am selben Tag ausprobiert) ist weg.
- **Auf Android** (`android.rs`): Die Bibliothek ist ES-DEs `ROMs/arcade` (vorhandene `x2.env`-Zeilen werden zu den Einstellungen), Spielen schreibt `x2.env` und startet die Spiel-Activity über JNI, Export und Build-Werkzeuge sind ausgeblendet, und das Fenster ist immersiv mit unserem Symbol auf dem Startbildschirm.
- **Zuerst die Machbarkeit:** Eine Spielbibliothek, per dlopen aus dem files-Verzeichnis der App geladen (beschreibbar, nicht die APK), führt KOF XII auf Android 16 mit 60 fps aus.
- **Auf dem Tablet getestet:** alle acht Spiele gefunden; KOF XII aus der App und über einen Intent im Stil von ES-DE gespielt; seine `x2.env` unverändert geschrieben.
- **Nicht unterstützte Spiele** werden auf beiden Plattformen mit ihrem Ordnernamen aufgeführt (IDs `other-<size>-<entry>`).

## 2026-11-16: Gezieltes Aufwecken; KOF XIII Climax hängt auf Android von der Stage ab {#2026-11-16-targeted-wakeups-kof-xiii-climax-is-stage-bound-on-android}

- **Gefunden:** In einem Climax-Kampf auf dem Tablet zeigte `X2_PROF` seine 13 Job-Threads in `wait_many` bei je ~60 % eines Kerns: Jedes Warten teilte sich eine Bedingungsvariable, also weckte jedes SetEvent / ReleaseSemaphore jeden wartenden Thread, der nachsah und wieder schlief.
- **Lösung:** Ein blockierter Thread wartet auf seiner eigenen Bedingungsvariable, eingetragen bei seinen Handles; eine Änderung weckt nur die Threads, die auf dieses Objekt warten (`X2_WAKE_ALL=1` stellt zum Vergleich das alte Verhalten her). Kein Spiel wurde schlechter: BlazBlue CS 15,2, CT 14,9, KOF '98 UM 14,3, KOF XII 17,2, KOF XIII 14,4, KOF MI 14,6 verspätete Frames pro 120 in Kämpfen.
- **Climax wird dadurch nicht behoben.** Ein erster Vergleich (46-74 verspätete Frames pro 120 vorher, 13-17 nachher) stellte eine schwere Stage gegen die leichte grüne. Climax wählt Stages zufällig, und per Screenshot bestimmt: Die grüne Stage hält 60 fps (13,8-14,5 verspätet pro 120); die Stages Tempel, Straße, Käfig und japanischer Tempel laufen mit etwa 50 (39-62 verspätet, Spiel-Thread 16,5-18,2 ms) mit beiden Arten des Aufweckens (Tempel: 61,8 Broadcast, 59,1 gezielt). Die Notizen zu 0.1.1 behaupteten anderes und wurden korrigiert.
- **SSF4** schwankt ebenfalls mit der Stage (Spiel-Thread 14-15,5 ms): 15-28 verspätete Frames pro 120, mit beiden Arten des Aufweckens etwa gleich.
- **Lehre:** Bei Spielen, die Stages zufällig wählen, muss die Stage bestimmt werden (Screenshot), bevor man zwei Läufe vergleicht.

## 2026-11-15: Die Uhr des Gasts rückt pro Present einen Frame vor {#2026-11-15-the-guests-clock-advances-a-frame-per-present}

- **In echten Kämpfen auf dem Tablet gefunden** (per Skript bis zum Kampf, mit Screenshots geprüft): BlazBlue CS hatte 21-41 verspätete Frames pro 120, CT 31-40, obwohl die Ausgabe im Schnitt 60 fps hatte. Die Frames des Spiel-Threads lagen selbst in Menüs bei 16,7-17,9 ms: Wie SSF4 und KOF MI kreisen die BlazBlues auf ihrem eigenen Timer, bis 1/60 s seit ihrem letzten Frame vergangen ist, und dieser Limiter schwebte gegen den Takt der Runtime (die Uhr des libretro-Frontends oder die eigenen 60 Hz des Players): Immer wenn die Schleife kurz nach einem Tick endete, verpasste der Frame ihn.
- **Lösung, für jedes Spiel:** Die Uhren des Gasts (QueryPerformanceCounter, timeGetTime, GetTickCount) rücken von einem Present zum nächsten mindestens 1/60 s vor. Wenn Present zurückkehrt, ist für das Spiel schon ein Frame vergangen, seine Schleife endet sofort, und den Takt bestimmt allein die Runtime. Über die Zeit bleibt die Uhr bei Echtzeit (der Rundentimer von SSF4 fällt pro 300 Frames um 5 s). `X2_FRAME_CLOCK=0` schaltet es ab.
- **Danach in Kämpfen gemessen:** BlazBlue CS 13-18 verspätete Frames pro 120, CT 15, KOF MI 14,6, KOF '98 UM 13-23, SSF4 14-16, das Niveau von RetroArchs eigenem Jitter; die Frames des Spiel-Threads der BlazBlues gingen von 16,7-17,9 ms (Kreisen) auf 10-14 ms (Arbeit).
- **Skripte:** KOF MI braucht drei Charaktere mit ihren Farben und die Reihenfolge (A, B, C), um einen Kampf zu erreichen; die Eingaben in BlazBlue CS landen in seinem Tastenkonfigurations-Panel, und der Auswahl-Timer wählt für es.

## 2026-11-15: Bekannte Probleme: Schriften und der Kampfbeginn von BlazBlue CT {#2026-11-15-known-issues-fonts-and-blazblue-cts-fight-start}

- **Der Credit-Zähler von KOF XII (macOS):** Die Zähler sind für die Ziffern von FOT-Matisse ausgelegt; die von Hiragino Sans W8 (0,77 em) schoben die zweite Ziffer des linken Zählers hinaus. Ultra-fette Schnitte werden jetzt auf W7 (0,74 em) abgebildet.
- **Fetter Text auf Android:** Fette Schnitte wurden nur als Bitmaps verstärkt, und KOF XII fordert Umrisse an (`GGO_NATIVE`), also kam sein schwerer Text in normaler Stärke heraus. Umrisse wachsen jetzt so, wie es FreeTypes `FT_Outline_Embolden` tut. Auf macOS mit dem stb-Backend und Hiragino W3 geprüft, dann auf dem Tablet. (Die Notiz gab KOF XIII die Schuld, das keinen GDI-Text zeichnet.)
- **Der Kampfbeginn von BlazBlue CT, auf dem Tablet gemessen** mit der Aufschlüsselung langsamer Replays von `X2_PACELOG` und mit `X2_PROF`:
  - `vkAllocateMemory` brauchte ~25 ms pro 64-MB-Block, fünf Blöcke in einem Replay (128 von 140 ms Texturerzeugung). Der Recorder meldet Texturen jetzt, sobald das Spiel sie erzeugt (`gfx_tex_create_hook`), und ein Thread legt ihre Blöcke an, während das Spiel noch lädt.
  - Eingereihte (verzögerte) Uploads kopierten ihre Daten, 100+ MB, in frische Allokationen; jetzt zeigen sie in ihren Frame, der wie bei GL über `Frame.refs` am Leben gehalten wird.
  - Auf der Seite des Spiels gingen ~230 ms in das Wachsen des Befehlspuffers des Frames: Mit dem Heap der Instanz kopierte ein großes `realloc`. Jetzt wird `mremap` verwendet, und große Befehlspuffer werden für das nächste Laden aufgehoben (`MADV_FREE` über 64 MB). Dateien werden nicht mehr zuerst mit `access()` geprüft (ein FUSE-Rundweg auf dem gemeinsamen Speicher von Android).
  - Ergebnis: Der schlimmste Frame des Renderers zu Kampfbeginn ging von 226-252 ms auf 31-92 ms. Der Lade-Frame des Spiels dauert je nach Stage 0,3-0,6 s, jetzt größtenteils die eigene Arbeit des Spiels.
- **RetroArch-Reset (Vulkan):** Das Spiel startet in einer frischen Instanz neu, wie bei einem Wechsel. RetroArch behält sein Device über einen Reset hinweg, also zerstört die laufende Instanz ihre Objekte und gibt deren Speicher frei (`gfx_vk_release`), die neue übernimmt den Kontext (`retro_x2_takeover`), und die alte leitet RetroArchs Kontext-Callbacks an sie weiter. Auf dem Tablet getestet: KOF XII zweimal zurückgesetzt, dann SSF4 einmal; der Speicher bleibt gleich, und Schließen gibt ihn zurück. Mit OpenGL heißt es weiterhin, dass Reset nicht unterstützt wird.
- **KOF MI auf Android:** Ein geskripteter Lauf (`X2_INPUT`, bis zur Szene vor dem Kampf: er wählt keine drei Charaktere und deren Reihenfolge) lief mit 57-60 fps, ein Drittel der Frames verspätet: Die Hauptschleife taktete sich über `timeGetTime` gegen die Uhr des Bildschirms. Ein Byte-Patch führt einen Frame pro Durchlauf aus; die verspäteten Frames gingen von 25-51 auf 12-17 pro 120. `mmioOpenA` liest jetzt aus dem Speicher (das Spiel öffnet für jeden gespielten Sound eine WAV; jedes Öffnen ist ein FUSE-Rundweg). Die Standalone-App von KOF '98 UM spielte einen geskripteten Kampf mit 60 fps. Ein vollständiges KOF-MI-Skript (drei Charaktere mit ihren Farben, die Reihenfolge mit A B C) erreichte dann echte Kämpfe: 59,5-60,5 fps, 13-17 verspätete Frames pro 120; Ladezeiten von ~1 s zu Kampfbeginn und 0,3-0,5 s pro nächstem Teammitglied, größtenteils die des Spiels.
- **Offen (am 2026-11-16 behoben):** Ein voller Upload-Ring wartete auf die GPU (einmal 76-88 ms, rund um die Charakterauswahl); ein Überlauf in einen zweiten Staging-Puffer würde das vermeiden.

## 2026-11-15: RetroArch wechselt Spiele ohne Neustart {#2026-11-15-retroarch-switches-games-without-a-restart}

Ein Spiel in RetroArch zu schließen und ein anderes zu laden, wurde früher abgelehnt ("RetroArch neu starten"): Gast-Threads lassen sich nicht anhalten, und der Zustand der Runtime ist global, also konnte ein zweites Spiel nicht in derselben Bibliotheksinstanz starten.

- **Eine Instanz pro Spiel:** Der von RetroArch geladene Core führt das erste Spiel aus; jedes spätere Spiel läuft in einer frischen Instanz derselben Datei (`android_dlopen_ext` mit `ANDROID_DLEXT_FORCE_LOAD` auf Android, anderswo eine temporäre Kopie), mit eigenen globalen Variablen. Die `retro_*`-Einstiegspunkte leiten an sie weiter. Die Umgebung wird vor jedem Spiel wiederhergestellt, damit die `x2.env` eines Spiels nicht ins nächste übergeht.
- **Was ein geschlossenes Spiel zurückgibt:** Sein 4-GiB-Gastraum wird unzugänglich neu gemappt (Seiten freigegeben), und auf ELF-Plattformen auch seine großen Heap-Blöcke: Der Core linkt mit `--wrap=malloc,...` (`runtime/src/heap.c`), Blöcke ab 256 KiB werden einzeln gemappt und beim Entladen freigegeben. Geparkte Threads, die später aufwachen, laufen auf dem freigegebenen Speicher in einen Fehler und bleiben geparkt (mit `x2_spawn` gestartete Threads werden von denen des Frontends unterschieden).
- **Auf dem Tablet gemessen** (KOF XII, BlazBlue CT, SSF4, KOF XII, BlazBlue CT, SSF4 in einer Sitzung): 67-80 MB pro Spiel freigegeben, 4-19 MB kleiner Blöcke bleiben; RetroArch lag nach dem sechsten Spiel bei 320 MB, gegenüber 750-1100 MB während eines Spiels.
- **Von ES-DE gestartet** beendet RetroArch seinen Prozess, wenn das Spiel schließt (und mit `quit_on_close_content`), also begann dieser Weg immer frisch.
- **Tests:** `retro_host --next <content>` schließt den Core zwischen Inhalten und öffnet ihn wieder, wie RetroArch.

## 2026-11-14: Shader-Hänger beim ersten Spielen: Metal-Batches, Cache der Android-App {#2026-11-14-first-play-shader-stalls-metal-batches-android-app-cache}

Beim ersten Spielen auf dem Mac stockte es bis zu 2 s am Stück: Metal kompilierte jeden Shader beim ersten Draw, der ihn nutzte, und Apples Compiler braucht 100-450 ms pro Shader (macOS speichert kompilierte Bibliotheken nach ihrem exakten Quelltext, also kompiliert ein erstes Spielen jeden davon). Gemessen über 75 s des Attract-Modus von SSF4 mit leerem Cache (`X2_MTL_COLD=1`, `X2_PACELOG=1`):

| | Stockzeit | Stocker ≥ 200 ms |
|---|---|---|
| vorher | 39,7 s | 60 |
| ungenutzte Textur-Überladungen entfernt | 19,3 s | 72 (kürzere) |
| Batches bei der Erzeugung | 9,2 s, davon 8,4 s in den ersten 10 s | 7, alle beim Start |

- **Kleinere Shader:** Das MSL-Präludium trug Sampling-Überladungen für jeden Texturtyp; sie zu instanziieren waren 300 ms einer Kompilierung von 450 ms. `sh_msl_prune` behält die, die ein Shader aufrufen kann (GLSL- / Vulkan-Ausgabe unverändert; alle 709 Shader der acht Spiele bestehen den Metal-Compiler).
- **Batches:** Shader werden kompiliert, wenn das Spiel sie erzeugt, auf seinen Ladebildschirmen, 64 pro Bibliothek (jeder in einem eigenen Namensraum, Pixel-Shader auch mit dem Alpha-Test), auf zwei Hintergrund-Queues. 100 Shader kompilieren in 0,8 s statt in 24. Spiele erzeugen Shader bei jedem Lauf in denselben Schüben, also treffen spätere Läufe den Cache von macOS: Die Startstocker von SSF4 gingen beim zweiten Lauf von 8,3 s auf 0,1 s. Ein Draw, der einen Shader eines offenen Batches braucht, kompiliert ihn sofort.
- **Offen:** Neue Pipelines kosten weiterhin je 5-45 ms (etwa 20, wenn eine Kampfszene zum ersten Mal erscheint, 250 ms insgesamt, selbst mit dem Cache von macOS).

**Android (Vulkan):** Die Standalone-App hatte keinen Shader- oder Pipeline-Cache: Ihr Cache-Ordner kam aus `HOME`, das Android nicht setzt. Jetzt nutzt sie den files-Ordner der App: Der zweite Lauf von SSF4 ging von 2,1 s Pipeline-Stockern in 80 s auf 0,1 s (der RetroArch-Core hatte seinen Cache schon). Beim ersten Spielen wird bei einem Draw, dem seine Pipeline fehlt, jetzt der Rest seines Frames durchsucht und jede fehlende Pipeline zusammen gebaut (Schlüssel aus den aufgezeichneten Draws vorhergesagt: alle 65 der ersten Szenen wurden benutzt). Der Treiber der Mali-G57 kompiliert sie einzeln, selbst auf vier Threads mit eigenen Caches, also kostet ein erstes Spielen weiterhin etwa 1,2 s beim Start und 0,5 s, wenn eine neue Szene zum ersten Mal erscheint.

## 2026-11-14: CI, Builds für Linux und Windows, versionierte Releases {#2026-11-14-ci-linux-and-windows-builds-versioned-releases}

- **CI** (`.github/workflows/ci.yml`): Recompiler, Werkzeuge, Runtime und x2-player werden bei jedem Push auf Ubuntu 24.04, macOS und Windows (MSYS2 CLANG64) gebaut; die Version muss in jeder Datei gleich sein.
- **Standalone für Linux und Windows:** standardmäßig Vulkan (glslang wie auf Android geholt), GL als Rückfall; SDL3 aus dem festgelegten Release gebaut, wo das System keins hat.
- **Windows-Portierung:** der Gastraum mit VirtualAlloc, Fehler über einen vektorisierten Handler, Spielbibliotheken mit LoadLibrary gegen die Importbibliothek von x2-player, GL 2+ über Zeiger (opengl32 hat nur 1.1), POSIX-Ersatz (`compat_win`: pread/pwrite an einem Offset, Zeitfunktionen, fnmatch, Speicherplatz), standardmäßig binärer Dateimodus. Der Launcher lädt dort llvm-mingw als Compiler herunter. In der CI gebaut; noch nicht mit einem Spiel ausgeführt.
- **Releases:** `tools/version.sh` hält die Version im Gleichschritt; `CHANGELOG.md` gibt jedem Release seine Notizen; ein `v*`-Tag baut den Launcher mit seinem Kit für die drei Systeme (`.github/workflows/release.yml`) und veröffentlicht ihn.

## 2026-11-14: DXT auf der GPU und verzögerte Uploads (Vulkan) {#2026-11-14-dxt-on-the-gpu-and-lazy-uploads-vulkan}

- **Ursache der Pause zu Kampfbeginn in BlazBlue CT:** Der Kampf lädt ~900 Texturen, über 100 MB, in einem Frame. Das Tablet hat kein S3TC, also wurde DXT auf der CPU dekodiert, und der Schwall ließ den Upload-Ring überlaufen, der dann auf die GPU wartete.
- **DXT auf der GPU dekodiert:** Die Blöcke gehen unverändert hoch, und ein Pass pro Upload dekodiert sie mit der Ganzzahl-Mathematik von gfx_dxt_decode in die Mip-Stufe: Frames von BlazBlue CT und KOF XIII sind pixelgleich mit der CPU-Dekodierung.
- **Verzögerte Uploads:** Uploads in Texturen, die noch kein Draw gelesen hat, warten in einer Warteschlange; das eigene Warten einer Textur wird aufgelöst, wenn ein Draw oder Blit sie liest, und der Rest tröpfelt mit 4 MB pro Frame hoch.
- **Ergebnis:** Der schlimmste Replay-Stocker zu Kampfbeginn ging von 0,5-0,6 s auf etwa 0,25 s. Immer noch eine Pause, aber kleiner.
- **Blinkende Böden (behoben):** Auf manchen Stages von BlazBlue CT verschwand mit Vulkan auf dem Tablet jeden zweiten Frame ein Laufsteg. Das Spiel gab jeden Frame dieselben Draws aus; ein Render-Pass, der ein Target fortsetzte, das der vorige Pass gespeichert hatte, ohne Layoutwechsel dazwischen, hatte keine Barriere, und Mali lud die Kacheln, bevor sie geschrieben waren. In diesem Fall warten Passes jetzt auf die früheren Speichervorgänge: Auf Arakunes Stage ging eine Aufnahme von 97 Blinkern auf keinen, und die GPU-Zeit von SSF4 ist unverändert.

## 2026-11-14: Keine Shader-Hänger mehr auf Vulkan {#2026-11-14-no-more-shader-hitches-on-vulkan}

- **Ursache:** Pipelines entstehen beim ersten Draw, der sie braucht. Mit warmen Caches war der Teil des Treibers schnell, aber das SPIR-V jedes Shaders aus einer eigenen Datei auf dem gemeinsamen Speicher von Android zu lesen kostete Millisekunden pro Datei, und Shader, die auf dem Gerät noch nie vorkamen, kompilierte glslang genau dann (bis zu 280 ms): die Ruckler bei neuen Treffereffekten. SSF4, 150 s Attract-Modus: 95 Pipelines über 2 ms, die langsamste 291 ms.
- **Lösung:** SPIR-V liegt in einer Paketdatei, die beim Start gelesen wird (`vk-spirv.pack`, ältere Dateien pro Shader einmalig übernommen), und die übliche Variante jedes Shaders wird kompiliert, wenn das Spiel ihn erzeugt, während des Ladens. Gleicher Lauf: keine Pipeline über 2 ms; die Vertex-Variante für Ganzzahl-Eingaben und Pixel-Varianten mit Alpha-Test entstehen weiterhin beim ersten Gebrauch.
- **SSF4 auf Vulkan:** 10 Minuten Attract-Kämpfe kosten auf dem Galaxy Tab A11 im Schnitt etwa 12 ms GPU-Zeit pro Frame und halten 60 fps; die Stages mit 50-55 fps waren die von OpenGL.
- **Debugging:** Die Vulkan-Statistikzeile zählt neue Pipelines und ihre Zeit; jede über 2 ms wird mit ihrer Shader-Aufteilung protokolliert.

## 2026-11-13: Metal ist Standard auf macOS {#2026-11-13-metal-is-the-default-on-macos}

- **Standard-Renderer:** Die Standalone-App rendert auf macOS mit Metal; `X2_RENDERER=gl` wählt OpenGL, das auch der Rückfall ohne Metal-Device ist. Die Regressions-Frames aller acht Spiele stimmen mit GL überein (Film- und Überblend-Frames variieren auf beiden Renderern von Lauf zu Lauf).
- **Overlays:** Metal zeichnet auch den FPS-Zähler und die Touch-Steuerung.
- **Touch-Tasten pro Spiel:** SSF4 bekommt sechs (LP MP HP über LK MK HK), und A-D von BlazBlue drücken seine eigenen Tasten (sie drückten die von KOF, also war B D).
- **Werkzeuge auf jedem Backend:** `X2_SHADER_DUMP` zog in den gemeinsamen Recorder; `X2_GPUTIME=1` meldet die GPU-Zeit pro Frame von Metal.

## 2026-11-13: Vulkan ist Standard auf Android; KOF MI auf dem Tablet {#2026-11-13-vulkan-is-the-default-on-android-kof-mi-on-the-tablet}

- **Standard-Renderer:** Der RetroArch-Core und die Standalone-App rendern auf Android mit Vulkan; `X2_RENDERER=gl` in `x2.env` wählt OpenGL ES. Auf Geräten ohne Vulkan 1.3 fällt die App selbst auf OpenGL zurück.
- **Durchlauf (RetroArch auf dem Tablet, GL gegen Vulkan):** Jedes Spiel läuft auf beiden mit 60 fps ohne Fehler. Die GPU-Zeit pro Frame liegt bei den leichten Spielen (BlazBlue CT, KOF XII, XIII Climax, '98 UM) nahe bei GL und in den Kämpfen von SSF4 18 % darunter.
- **KOF Maximum Impact Regulation A auf Android:** Introfilm und Attract-Modus laufen in RetroArch und der App mit 60 fps, auf Vulkan und auf GL. Kämpfe noch nicht gespielt.
- **Korrektur:** CPU-Uploads in ein BGRA-Render-Target (das Film-Overlay von KOF MI) hatten auf Vulkan, wo Render-Targets RGBA8 sind, Rot und Blau vertauscht.
- **Overlays auf Vulkan:** Die Touch-Steuerung und der FPS-Zähler der App werden auch vom Vulkan-Present gezeichnet (sie gab es nur bei GL), also behält die App sie mit Vulkan als Standard.

## 2026-11-13: Vulkan-Backend auf Android {#2026-11-13-vulkan-backend-on-android}

- **`gfx_vk.c`** (`X2_RENDERER=vulkan`, Android-Standalone-App), entwickelt auf dem Galaxy Tab A11 (Mali-G57, Vulkan-1.4-Treiber):
  - Dynamic Rendering, Push-Deskriptoren, dynamischer Tiefen- / Stencil- / Cull-Zustand;
  - Shader: eine Vulkan-GLSL-Ausgabe beider Übersetzer, auf dem Gerät von glslang zu SPIR-V kompiliert;
  - Löschen eines ganzen Targets wird zu Load-Ops; Passes ohne Tiefentest lassen den Tiefenpuffer in Ruhe; Barrieren nennen die genauen Stufen.
- **Korrektheit:** Die Frames von KOF '98 UM sind pixelgleich mit GL auf dem Mac; die von KOF XIII mit GL auf dem Tablet. SSF4, KOF XII und BlazBlue CT stimmen bis auf das Timing (Überblendungen, Animation) mit GL überein.
- **In RetroArch:** Der Core handelt sein Vulkan-Device mit RetroArch aus (die Features, die das Backend braucht) und übergibt jeden Frame mit `set_image`; `X2_RENDERER=vulkan` in der `x2.env` des Spiels wählt es. SSF4 läuft mit 59-60 fps außer in einigen Kampfszenen (GPU 16,6 ms gegen 13 ms bei GL); KOF '98 UM mit 60 fps.
- **Geschwindigkeit (SSF4 auf dem Tablet, RetroArch):** Passes überlappen jetzt (eine gesampelte Textur hält nur Pixel-Shader zurück), Render-Targets sind RGBA8 wie bei GL. Kämpfe: 10,5 ms GPU-Zeit pro Frame gegen 13 ms bei GL (das Intro 10 gegen 11,6), durchgehend 60 fps. `X2_GPUTIME=2` liefert auch auf Vulkan die GPU-Zeit pro Render-Target.
- **Caches:** Kompiliertes SPIR-V und der Pipeline-Cache liegen im Shader-Cache-Ordner (zusammen mit den Programm-Binaries von GL). Kompilieren während des Introfilms von BlazBlue CS hatte dessen Decoder CPU-Zeit entzogen (blockige Frames beim ersten Lauf).
- **Fairer Vergleich:** Kämpfe haben zufällige Stages, also werden GL und Vulkan an Läufen verglichen, deren Szenenfolgen übereinstimmen: Kämpfe 10,4 ms gegen 12,7 (18 % weniger GPU-Zeit), das Intro 10,2 gegen 11,4; leichte UI-Szenen 2,0 gegen 1,66.

## 2026-11-13: Metal-Backend {#2026-11-13-metal-backend}

- **Shader in Metal Shading Language:** Beide D3D-Shader-Übersetzer schreiben auch MSL. Alle 705 Shader, die die acht Spiele in den Regressionsläufen erzeugen, kompilieren mit dem Metal-Compiler, Warnungen eingeschlossen; die GLSL-Ausgabe ist byteidentisch zu vorher.
- **Renderer-Aufteilung:** Die Aufzeichnung (`gfx_record.c`) ist vom GL-Replay getrennt, sodass andere Backends dieselben Frames abspielen.
- **`gfx_metal.m`** (`X2_RENDERER=metal`, macOS-Standalone): Jeder deterministische Regressions-Frame der acht Spiele ist pixelgleich mit GL. Die abweichenden Frames sind Filme und Animationen, die zu anderen Zeitpunkten erfasst wurden.
- **Als Nächstes:** Metal als Standard auf macOS nach weiteren Spieltests, dann das Vulkan-Backend für Android, Windows und Linux.

## 2026-11-13: Der Launcher {#2026-11-13-the-launcher}

- **Desktop-App** (`launcher/`, Tauri):
  - eine Bibliothek von Spielordnern, an ihren Programmdateien erkannt;
  - Einstellungen pro Spiel;
  - Spielen / Stoppen mit der Ausgabe des Spiels in einem Log.
- **Builds auf dem Computer des Nutzers:**
  - Spiele werden in eine Bibliothek rekompiliert, die `x2-player` lädt;
  - RetroArch-Cores und die Android-App werden über den CMake-Build exportiert.
- **Build-Werkzeuge werden bei Bedarf heruntergeladen** (clang, CMake, Ninja, das Android-NDK), in den Ordner des Launchers, und gegen ihre veröffentlichten Prüfsummen geprüft. Das heruntergeladene clang braucht kein OS-SDK (`runtime/include/sdkless/`).
- **Auf macOS geprüft:** ein Bibliotheks-Build von KOF '98 UM, pixelgleich mit dem CMake-Build, und ein Export des Android-Cores nur mit heruntergeladenen Werkzeugen.

## 2026-11-13: KOF Maximum Impact Regulation A spielbar {#2026-11-13-kof-maximum-impact-regulation-a-playable}

- **Direct3D-8-Schicht** über der D3D9-Implementierung (Vertex-Shader aus Deklarations-Tokens, Sampler-States über Texture Stage States, State Blocks).
- **DirectDraw-YUY2-Overlay** für den Introfilm (`hle/ddraw.c`).
- **Recompiler:** zusätzliche Code-Abschnitte werden gefunden; sättigende, mittelnde, Multiply-Add- und Pack-Befehle von MMX / SSE2; 16-Bit-`pushf` / `popf`.
- **Runtime:** laufwerksrelative Pfade; freigegebene Surfaces werden gelöscht.

## 2026-11-13: KOF Maximum Impact Regulation A begonnen {#2026-11-13-kof-maximum-impact-regulation-a-started}

- **C-Runtime als DLL:** die 93 Importe von `MSVCR80.dll` implementiert (`hle/msvcrt.c`). Der Loader bindet Datenimporte wie `_acmdln`.
- **Weitere Windows-Teile:** `mmio*`-Datei-I/O für seine WAVs (`hle/mmio.c`), Fenster- / GDI- / `lstr*`-Stubs, `D3DXCreateTextureFromFileA`.
- **Stand:** Das Spiel startet seine Threads, öffnet JVS und erzeugt sein Fenster und braucht dann Direct3D 8, seinen Renderer. Diese Schicht kommt als Nächstes.

## 2026-11-13: KOF '98 Ultimate Match, das erste Type-X-Spiel {#2026-11-13-kof-98-ultimate-match-the-first-type-x-game}

- **Läuft auf macOS:** Attract-Modus, Teamauswahl und Kämpfe mit vollständigen Stages und Ton.
- **Fixed-Function-Pipeline:** generierte vs_2_0- / ps_2_0-Shader für `SetFVF`-Draws und Texture Stage States (`gfx/ffp.c`). Draws mit Vertex-Shader, aber ohne Pixel-Shader, die vorher übersprungen wurden, werden jetzt auch gerendert.
- **Vortransformierte (XYZRHW) Vertices** überspringen den gebundenen Vertex-Shader, wie in D3D9.
- **Threads und Synchronisation:** Thread-Stacks werden freigegeben, wenn ein Thread endet, und `PulseEvent` gibt die Threads frei, die in diesem Moment warten.
- **Programmdatei:** als `game.exe` oder `launcher.exe` gefunden. Der 16:9-Zuschnitt gilt nur für KOF XIII Climax, also behalten echte 4:3-Spiele ihr volles Bild.
- **Auf dem Tablet:** KOF '98 UM mit 60 fps in RetroArch, fünf Minuten ohne Stocken. Dafür brauchte es wiederverwendbare Timer-Threads: Einmal-Timer erschöpften die Handle-Tabelle. Die Absturzkorrektur von BlazBlue CT ist über drei vollständige geskriptete Kämpfe bestätigt; seine Ladepausen liegen jetzt bei 0,3-0,5 s.

## 2026-11-13: BlazBlue CT auf Android {#2026-11-13-blazblue-ct-on-android}

- **Auf dem Tablet:** 60 fps im Attract-Modus und in Kämpfen in RetroArch. Ladepausen von 0,3-0,7 s bei der Charakterauswahl und zu Kampfbeginn bleiben.
- **Sprite-Decoder:** CTs eigener Sprite-RLE-Entpacker wurde nativ; pixelgleich.
- **Effekte:** D3DX-Texturparameter beginnen mit NULL. CT zeichnete, bevor es einen setzte, was auf dem Tablet zu Kampfbeginn abstürzte. Die Korrektur braucht noch eine Prüfung auf dem Tablet.
- **Doku:** diese Dokumentation, mit dem Stand der gesamten Type-X- und Type-X2-Bibliotheken.

## 2026-11-08: BlazBlue Calamity Trigger {#2026-11-08-blazblue-calamity-trigger}

- **Läuft auf macOS:** Attract-Modus, Charakterauswahl und Kämpfe.
- **Recompiler:** Flag-Importer für MSVCs `/RTC`-Prüfungen; die Discovery läuft bei verworfenen Lücken nicht mehr in Schleifen.
- **I/O-Board:** JVS beantwortet den Handshake mit dem I/O-Board-Controller von CT.
- **Threads:** Ein Thread, der sich selbst anhält, blockiert jetzt.

## 2026-11-08: BlazBlue Continuum Shift {#2026-11-08-blazblue-continuum-shift}

- **Grafik:**
  - kompilierte D3DX-Effekte (fx_2_0-Parser, Preshader-VM, `ID3DXEffect`);
  - ps_1_x-Shader;
  - `StretchRect` als GPU-Blit.
- **Introfilm:** über den eigenen DirectShow-Renderer-Filter des Spiels.
- **Steuerung:** 8-Tasten-Belegungen pro Spiel und geskriptete Eingaben für Spieler 2.
- **Android:** native Sprite-RLE, BGRA-Swizzle-Uploads und `UpdateTexture` aus der Quelle: Die schlimmste Pause ging von ~430 auf ~230 ms. Das Beenden ist sauber.
- **Projekt-Setup:** Lint-Konfiguration (`.clang-format`, `.clang-tidy`, `tools/lint.sh`), `CLAUDE.md` / `AGENTS.md`.

## 2026-11-07: Super Street Fighter IV Arcade Edition {#2026-11-07-super-street-fighter-iv-arcade-edition}

- **Was SSF4 brauchte:** D3D9-Shader-Assembly, mehrere Render-Targets, Winsock-Stubs und einen Patch für den Frame-Limiter.
- **Beschleunigungen auf Android:**
  - ein Frame in Arbeit;
  - Shader-Varianten mit Alpha-Test;
  - fp16-Pixel-Shader;
  - RGB565 für DXT1;
  - Thread-Prioritäten.
- **Profiling-Schalter:** `X2_PROF`, `X2_CSPROF`, `X2_GPUTIME`, `X2_AB`.

## 2026-11-06: RetroArch-Core, Android, KOF XIII Climax {#2026-11-06-retroarch-core-android-kof-xiii-climax}

- **RetroArch-Core:** ein libretro-Core mit allen Spielen, ein gemeinsamer Startweg und das Test-Frontend `retro_host`.
- **Android:** das Schrift-Backend mit stb_truetype, ein Touch-Overlay und die Einbindung in ES-DE.
- **Climax:**
  - Flags aus den x87-Hilfsfunktionen der MSVC-CRT herausgetragen (`sin` korrigiert);
  - 2×-Backbuffer mit 16:9-Zuschnitt.
- **Steuerung:**
  - die Tastennummerierung von KOF im I/O-Test geprüft;
  - FBNeo-kompatible Pad-Belegung;
  - Select gedrückt halten für das Testmenü.
- **Ladepausen:**
  - verzögerte Textur-Uploads;
  - Natives für zlib und eine Byte-Füllschleife.

## 2026-11-05: Erstes Release {#2026-11-05-first-release}

- **Recompiler:** Discovery und der Lifter x86 → C.
- **Runtime:**
  - Win32, D3D9 und DirectSound;
  - DirectShow-Filme über FFmpeg;
  - das JVS-Board;
  - der GL-Renderer.
- **Spiele:** KOF XII läuft im Attract-Modus und im Spiel mit 60 fps auf macOS; KOF XIII Climax in der Inbetriebnahme.
