<!-- translated from docs/Progress-Log.md at 94cebc6 -->

# Fortschrittsprotokoll

Meilensteine, die neuesten zuerst. `git log` enthält die Details.

## 2026-12-17: Konsolen-Controllerbelegungen als Standard {#?}

- Die Standard-Gamepad-Belegung jedes Spiels (`padmap.c`, `controls.ts` des Launchers) ist jetzt die seiner PS3- / Xbox-360-Version, aus den Handbüchern und Guides der Konsolenfassungen: jedes KOF wie KOF XII / XIII (A C auf Square Triangle, B D auf Cross Circle, L1 A+C, L2 B+D, R1 A+B, R2 C+D); die PS3-Facebuttons von BlazBlue CS für BlazBlue CT / CS, Chaos Breaker und Samurai Shodown EoD (A B C D auf Square Triangle Circle Cross); die eigene von Persona 4 Arena (A B C D auf Square Cross Triangle Circle). Der Standard von SSF4 AE war bereits der der PS3.
- Für keine Konsole gefunden: die vollständigen Tastenbelegungen von Samurai Shodown Sen und Dark Awake (der PS3-Port von Chaos Breaker), die Schultertasten von KOF '98 UM und 2002 UM; diese Spiele folgen ihrer Familie.

## 2026-12-14: Die MIDI-Musik von Chaos Breaker (DirectMusic) {#?}

- Chaos Breaker spielt seine 38 BGM-Stücke (`sound/midi/NN.mid`) über DirectMusic 8 ab; `CoCreateInstance(CLSID_DirectMusic)` schlug fehl, sodass das Spiel abgesehen von seinen Soundeffekten stumm lief (gemeldet in [#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).
- Was das Spiel nutzt, aus seinem Code gelesen: `IDirectMusic8` (`SetDirectSound`, `GetDefaultPort`, `Activate`, `EnumPort`), die Performance (`InitAudio`, `PlaySegmentEx`, `StopEx`, `CloseDown`, `GUID_PerfMasterVolume` für Lautstärke und Überblendungen), den Loader (`GetObject` aus dem Speicher) und Segmente (`SetRepeats`, Schleifen über das ganze Segment). Jeder Stückwechsel baut alles ab und neu auf.
- `hle/dmusic.c` implementiert diese Objekte mit einem Sequencer auf TinySoundFont (MIT, `tsf.h` / `tml.h`), gemischt von `x2_dsound_mix`, sodass die Musik der Audio-Uhr folgt. Die SoundFont ist GeneralUser GS 2.0.3, mit `.incbin` (`x2/embed.h`) in die Bibliothek des Spiels eingebettet und über neue `X2GameTables`-Felder referenziert; CMake und der Launcher laden sie aus dem Release-Asset des Projekts herunter und prüfen ihren SHA-256.
- Pegel, gemessen mit dem neuen WAV-Dump `X2_AUDIO_DUMP`: Bei 0 dB erreichte die Attract-Musik Spitzen von +5 dBFS, etwa 10 dB über den Soundeffekten der Kämpfe; der Synthesizer rendert jetzt mit -12 dB (Musik um -21 dB RMS, Spitzen -6 bis -10 dBFS bei der Standard-Gesamtlautstärke des Spiels von -3.7 dB).
## 2026-12-11: Der Datenordner lässt sich verschieben; Vulkan im Desktop-RetroArch-Core {#?}

- **Info → Datenordner → Ändern…** ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15): Einstellungen und Builds auf demselben Laufwerk wie die Spiele, erhalten über eine Neuinstallation des Betriebssystems hinweg):
  - `datadir.rs` ermittelt den Ordner: `X2_DATA`, dann `portable.txt` neben der App (Windows: der Ordner des Launchers; Linux: der des AppImage) für `data/` dort, dann der Pfad in `data-folder.txt` im Standardordner, dann der Standard. `data_dir()` von `x2-player` folgt derselben Reihenfolge.
  - Beim Ändern werden nur die Elemente des Launchers verschoben (der Speicher der Web-View teilt sich unter Linux den Standardordner), über Laufwerke hinweg wird kopiert, wobei die Symlinks von LLVM erhalten bleiben, `work/build` wird verworfen (CMake-Caches enthalten ihren Pfad), dann startet die App neu. Ein Ziel, das bereits eine `config.json` hat, wird übernommen, ohne etwas zu verschieben.
  - Unit-Test: Verschieben, Ablehnungen (fremde Dateien, ein Ordner innerhalb des aktuellen), Übernehmen, Zurückverschieben. Der Player fand eine Bibliothek und ihre Einstellungen über `data-folder.txt` unter einem Scratch-HOME und fiel auf den Standard zurück, wenn der Ordner fehlte.
- **Vulkan im Desktop-RetroArch-Core** (Linux, Windows; ein Schritt zu einem Raspberry-Pi-Core):
  - Der Vulkan-Pfad des Cores (die Aushandlungsschnittstelle von RetroArch, `gfx_vk.c` auf dessen Gerät) war per Build-Entscheidung nur für Android. Er wird jetzt auch für Linux und Windows gebaut (`X2_CORE_VULKAN`, an).
  - `gfx/vk_api.h`: Mit `X2_VK_LOAD` wird der Core mit `VK_NO_PROTOTYPES` kompiliert und holt alle 89 Einstiegspunkte, die er aufruft, über `vkGetInstanceProcAddr` von RetroArch (bei der Geräteerstellung und erneut in `context_reset` für eine frische Bibliotheksinstanz). Es wird keine Vulkan-Bibliothek gelinkt, daher lädt der Core auch dort, wo es keinen Vulkan-Treiber gibt. Header: die des Systems, sonst heruntergeladene Vulkan-Headers.
  - Der Linux-Core linkt libstdc++ statisch (glslang ist C++), um auf älteren Distributionen zu laden.
  - Hier für Windows cross-gebaut: Die DLL importiert keine Vulkan- oder C++-Runtime-DLL und exportiert nur `retro_*`. Die Cores für macOS und Android bauen unverändert. Noch nicht in RetroArch unter Linux oder Windows ausgeführt.

## 2026-12-11: Spiele starten ohne den Launcher; zwei Meldungen aus dem Code der Spiele beantwortet {#?}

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

## 2026-12-08: Die Treffersounds von KOF MI RA {#?}

- **Einmal-Puffer spulen an ihrem Ende zurück.** Gemeldet als „einige Schlag-Soundeffekte stumm“
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)). Das Spiel dupliziert jeden
  Sound in einen Pool und spielt die Kopien erneut nur mit `Play` ab (6 Aufrufe von
  `SetCurrentPosition` in einem Kampf). `advance` (`dsound.c`) ließ einen nicht schleifenden
  Puffer, der bis zu seinem Ende gespielt hatte, mit dem Cursor dort stehen, sodass 70 von
  133 Wiedergaben in einem gescripteten Kampf am Ende begannen und sofort stoppten.
  DirectSound (und Wine) setzen den Cursor auf 0 zurück: Das geschieht jetzt auch hier; der
  Ton des Kampfes ist mit den zurückgekehrten Treffern im Schnitt 3.8 dB lauter.

## 2026-12-07: zwei Spieler an einer Tastatur {#?}

- **Tasten als Gamepads.** Die Tastatur des eigenständigen Players war fest belegt (Pfeile und
  Z X C V für Spieler 1, nur Start und Münze für Spieler 2). Die Tasten jedes Spielers stehen
  jetzt für ein Gamepad: Richtungen, Start, Münze und die zehn Tasten des Gamepads, die
  drücken, was die Gamepad-Belegung des Spiels angibt, sodass jedes Spiel seine Tasten
  bekommt und ein eigenes `X2_PAD` auch für die Tasten gilt. Die Tasten werden nach Position
  benannt, wie Browser sie benennen (KeyboardEvent.code), sodass der Tastatur-Abschnitt des
  Launchers sie beim Drücken erfasst und `X2_KEYS` mit den Abweichungen von den Standards
  speichert (`keymap_init`, `platform_sdl.c`).

## 2026-12-07: Auflösung, Seitenverhältnis und Anzeigemodus für jedes Spiel {#?}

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

## 2026-12-06: Der Launcher liest die Ausgabe der Spiele unabhängig von ihrer Kodierung {#?}

- **Spiele froren ein, wenn sie aus dem Launcher gestartet wurden**, sobald sie eine Zeile
  ausgaben, die kein UTF-8 war: Der Launcher las ihre Ausgabe mit `lines()` von Rust, das bei
  ungültigem UTF-8 fehlschlägt, und `map_while(Ok)` beendete den Leser. Danach leerte niemand
  mehr die Pipe, sodass das Spiel bei einem späteren Schreibvorgang blockierte. KOF '98 UM gibt
  bei der Teamauswahl Shift-JIS aus und fror bei SAVE&EXIT in seinem Testmenü ein
  ([#14](https://github.com/PabloVSouza/typex2-recomp/issues/14)); aus einer Shell gestartet,
  passierte das nie. `output_lines` (`lib.rs`) ersetzt stattdessen ungültige Bytes, für das
  Spiel und für die Build-Tools.

## 2026-12-06: Der gestreamte Sound von Gouketsuji {#?}

- **DirectSound-Puffer, deren Größe keine ganzen Frames umfasst,** spielen als Byte-Ring:
  Gouketsuji streamt Blöcke von 22050 Bytes in 16-Bit-Stereo-Puffer von 56447 Bytes, an
  Offsets modulo der Größe, sodass jeder Umlauf verschiebt, wo die Frames beginnen (dort um
  3 Bytes). Der Mixer verfolgt diese Phase und liest Frames über das Pufferende hinweg; an
  Frames ausgerichtete Lesezugriffe hatten die Musik nach dem ersten Umlauf in Rauschen
  verwandelt ([#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)). Puffer aus
  ganzen Frames (alle anderen Spiele) lesen genau wie zuvor.

## 2026-12-05: Volumentexturen {#?}

- **Volumentexturen (3D)** in allen drei Renderern (GL `GL_TEXTURE_3D`, Metal
  `MTLTextureType3D`, Vulkan-3D-Images), D3D9- / D3D8-`CreateVolumeTexture` (LockBox,
  UnlockBox, GetLevelDesc) und `D3DXCreateVolumeTextureFromFileInMemoryEx` von D3DX.
  Uploads adressieren Schicht z von Level l als `z << 4 | l`, wie es Cube-Faces tun; das
  Frontend konvertiert Volumen nach BGRA8 (oder behält RGBA16F / RGBA32F), sodass die
  Renderer keine komprimierten oder 16-Bit-3D-Formate behandeln. Persona 4 Arena lädt eine
  (128×128×8 DXT1) für einige Stages und stürzte dort ohne sie ab
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).

## 2026-12-02: jedes Spiel auf macOS und Android von Hand getestet {#?}

- Der Maintainer hat jedes unterstützte Spiel auf macOS und in der Android-App gespielt,
  außer Samurai Shodown: Edge of Destiny (in Arbeit); die Dokumentation streicht die Hinweise
  „gescriptet“ und „noch nicht von Hand gespielt“. Die Status unter RetroArch sind unverändert.

## 2026-12-01: Persona 4 The Ultimate in Mayonaka Arena; XACT 3 {#?}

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

## 2026-11-30: Chaos Breaker {#?}

- **Chaos Breaker** (Type X, 2004, `chaosbreaker`), das erste Spiel auf Taitos eigener
  Engine, läuft auf macOS: Attract-Modus, Münze / Start, How to Play, Charakter- und
  Reihenfolgeauswahl, Kämpfe mit funktionierender Eingabe, das Testmenü; Metal und GL
  zeichnen dieselben Frames. Es brauchte zwei Win32-Aufrufe (den Arbeitsbereich von
  `SystemParametersInfoA`, `SearchPathA`); Direct3D 8 läuft über D3D9 wie bei KOF MI
  Regulation A, und das I/O-Board ist JVS auf COM2.
- Sein Panel ist das von BlazBlue (A B C D auf SHOT1-4), daher kommt es zu dieser Familie in
  `padmap.c`, den Stick-Voreinstellungen des Cores und den Belegungen des Launchers. KOF '98
  UM FE, heute früher hinzugefügt, fehlte in der KOF-Stick-Voreinstellung des Cores.

## 2026-11-30: The King of Fighters '98 Ultimate Match Final Edition; BMP-Dateien in D3DX {#?}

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

## 2026-11-26: Leere Textur-Slots lesen sich als transparentes Schwarz (die Stage von Bang in BlazBlue CT) {#?}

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

## 2026-11-26: Thread-IDs, bevor der Thread läuft; der Core gibt in einem eigenen Thread wieder (Gouketsuji mit 60 fps in RetroArch) {#?}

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

## 2026-11-26: 0.7.0; Shift-JIS für die NESiCAxLive-Spiele {#?}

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

## 2026-11-25: Belegungen der Touch-Tasten; der RetroArch-Core bekommt jede Einstellung, pro Spiel; 16-Bit-Texturen in OpenGL ES {#?}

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

## 2026-11-25: The King of Fighters 2002 Unlimited Match {#?}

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

## 2026-11-25: Gouketsuji Ichizoku Matsuri Senzo Kuyou; Write-after-Write-Barrieren in Vulkan {#?}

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

## 2026-11-23: Freigegebene Texturen geben ihre Level frei (Absturz von BlazBlue CT) {#?}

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

## 2026-11-19: RetroArch-Eingaben auf Android, der Text von SSF4 unter Vulkan {#?}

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

## 2026-11-18: Samurai Shodown: Edge of Destiny mit 60 fps auf Android (SD-Modus) {#?}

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

## 2026-11-18: Samurai Shodown: Edge of Destiny auf Android, im Launcher {#?}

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

## 2026-11-17: Die Kämpfe von Samurai Shodown: Edge of Destiny werden gerendert {#?}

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

## 2026-11-17: Samurai Shodown: Edge of Destiny bootet {#?}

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

## 2026-11-17: Speicherstände in RetroArch auf Android getestet {#?}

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
