<!-- translated from docs/Launcher.md at 79c41eb -->

# Launcher

> **Übersetzung vom Stand 2026-12-21.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Launcher.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

![Die Bibliothek des Launchers auf einem Mac](../images/launcher-library.jpg)

Der Launcher ist eine Desktop-App für macOS, Linux und Windows und die Type-X2-App
unter Android. Auf einem Computer macht er aus den Spielen, die Sie besitzen, native Builds,
ohne Terminal:

- **für diesen Computer**, um sie im Launcher zu spielen;
- **für andere Plattformen**: den RetroArch-Core für Android, Spielpakete für
  die Android-App oder den RetroArch-Core für diesen Computer.

Unter Android spielt er sie: Die Bibliothek kommt aus dem ROMs-Ordner von ES-DE und der Code jedes
Spiels aus seinem Paket ([Android und RetroArch](Android-and-RetroArch.md#the-app)).

Es ist eine Tauri-App (Backend in Rust, Frontend in React) in `launcher/`.

## Was er kann {#what-it-does}

| Seite | |
|---|---|
| Bibliothek | Spielordner hinzufügen oder einen Ordner durchsuchen, der mehrere enthält (bis zu 4 Ebenen tief; versteckte Ordner werden übersprungen; die erste Kopie jedes Spiels zählt). Ein Spiel wird an seiner `game.exe` / `launcher.exe` erkannt (Größe des PE-Image und Einsprungpunkt), der Name des Ordners spielt also keine Rolle. Noch nicht unterstützte Spiele werden ebenfalls aufgeführt, unter dem Namen ihres Ordners, als *Noch nicht unterstützt*. |
| Einstellungen | Tabs. **Allgemein:** die Sprache, Updates (unten), der Datenordner mit **Ändern…** ([Der Datenordner](#the-data-folder)) und **Zum PATH hinzufügen**, das `x2-player` in den PATH des Benutzers legt ([Ohne den Launcher spielen](#playing-without-the-launcher)). **Erstellen** (Desktop): Build-Jobs und das Android NDK. **Controller:** die Steuerung für alle Spiele (`pages/settings/ControlsSettings.tsx`, gespeichert als `Controls` in `config.json`): der Controller jedes Spielers (`device`, `device2`: ein Controller nach Name, wie `x2-player --list-pads` ihn ausgibt, oder die Tastatur; für jedes Spiel als `X2_PLAYER1` / `X2_PLAYER2` geschrieben), Tastennamen, die Bauform (ein Controller mit der Standardbelegung des Spiels oder ein Arcade-Stick: 4 in einer Reihe, 3 + 3, 4 + 4, 4 + 4 mit L1 / L2 vorne, `STICK_PRESETS`; für jede Art von Spiel auf einmal festgelegt, die Zeichnung folgt ihr: `art`, `art2`), eine Belegung pro Art von Spiel (`games::family`: kof, sf4, bb; `pads`, und `pads2`, wenn Spieler 2 eine eigene hat, `own2`) und die Tastatur (`keys`, gezeichnet auf einer Tastatur pro Spieler, `KeyboardMap`). Ein Spiel folgt diesen Einstellungen, außer es hat eine eigene Steuerung (`GameSettings::own_controls`; in älteren Einstellungen nicht gesetzt: eigene, wenn eine Belegung oder Tasten gesetzt waren); `GameSettings::resolved` liefert, womit es läuft, geschrieben in seine `x2.env` mit einer ersten Zeile (`FROM_CONTROLS`), die dafür sorgt, dass ein Spiel weiter folgt, wenn Android die Datei wieder einliest. Beim Speichern der Seite wird jedes Spiel neu geschrieben, das ihr folgt. Angepasste Spiele werden aufgelistet, jedes kann wieder folgen. |
| Spiel | Für diesen Computer bauen oder neu bauen, Spielen / Beenden, Anzeigeoptionen (Vollbild, VSync, FPS-Zähler, Render-Skalierung, die Auflösung bei Spielen mit SD-Modus, das Seitenverhältnis, der Vollbild-Anzeigemodus für einen CRT; unter Android das Touch-Pad und seine Tasten: das Layout dieses Projekts, Neo Geo oder eigenes, zwei Reihen zu vier, gespeichert als `X2_TOUCH_BUTTONS`), die Controller-Belegung (Voreinstellungen pro Spiel; eine Zeichnung des Controllers oder Arcade-Sticks des Spielers (4 in einer Reihe, 3 + 3, 4 + 4, 4 + 4 mit L1 / L2 vorne: `STICK_ROWS` in `padArt.ts`, das auch die Belegung jeder Spielfamilie pro Stick enthält, angewendet durch *Belegung dieses Spiels verwenden*), ein gezeichneter Controller mit dem, was jede Taste im Spiel tut, gehaltene Tasten leuchten, ein Klick auf eine Taste wählt ihre Aktion; auf einer schmalen Seite, bei Handys und Tablets im Hochformat, das Pad allein mit einer Liste seiner Tasten darunter; oder Aktion für Aktion: Zuweisen, dann die Controller-Taste drücken; gespeichert als `X2_PAD`-Zeile. Die Tastennamen folgen dem angeschlossenen Controller: Xbox oder PlayStation, unterschieden am Namen aus der Gamepad API (`padKind` in `gamepad.ts`), oder von Hand gewählt und gemerkt; ist kein Controller zu sehen, werden beide gezeigt. Unter Android gibt die App jede Controller-Taste und jeden Trigger direkt an die Seite weiter, sodass auch Sticks zugewiesen werden können, die Android nicht kennt und deren L2 / R2 Trigger sind), auf dem Desktop in einem Tab Tastatur neben dem Controller die Tasten beider Spieler (eine Taste anklicken, die neue drücken; gespeichert als `X2_KEYS` mit den Einträgen, die vom Standard abweichen; die Pfeiltasten erreichen die Erfassung, nicht die Seitennavigation), Log-Detail und zusätzliche `X2_*`-Schalter. |
| Export | Ein Ziel und Spiele wählen; das Ergebnis landet im Ordner `exports/<target>/` des Launchers. Ein Android-Export kann direkt auf ein angeschlossenes Gerät gehen (USB-Debugging oder mit `adb` gekoppeltes WLAN-Debugging): **An Gerät senden** legt Spielpakete in den Ordner der Type-X2-App (sie installiert sie beim Öffnen) oder kopiert den Core nach `RetroArch/downloads/` für *Install or Restore a Core* in RetroArch. |
| Build-Tools | Was das Bauen braucht, woher jedes Werkzeug kommt, Downloads und ihre Entfernung. Die Android-Platform-Tools (`adb`, für An Gerät senden) werden ebenfalls hier heruntergeladen oder kommen aus dem Android SDK. |
| Log | Die Ausgabe des Spiels und die Ausgabe der Build-Tools. **Problem melden** kopiert einen Bericht (Launcher-Version, System, Build-Status jedes Spiels, die letzten 200 Zeilen beider Logs; Home-Ordner als `~` angezeigt) und öffnet ein neues GitHub-Issue, in das er eingefügt werden kann. |
| Info | Was der Launcher ist: die Richtlinie gegen Piraterie ([Richtlinie](Policy.md)), optionale Links zur Unterstützung des Projekts (dieselben wie in `.github/FUNDING.yml`) und die Installation (Version, Kit). Seine Einstellungen stehen auf der Seite Einstellungen. |

**Spielgrafiken.** Die Karten der Bibliothek und die Spielseite zeigen Bilder zu jedem Spiel: zuerst die eigenen, von ES-DE gescrapten Medien des Benutzers (Fanart, Screenshots, Titelbildschirme, Miximages, dann Cover, benannt nach dem Ordner des Spiels, im Medienordner von ES-DE: `~/ES-DE/downloaded_media`, `/storage/emulated/0/ES-DE/downloaded_media` unter Android oder das in ES-DE gesetzte MediaDirectory), sonst das Bild der Konsolenportierung des Spiels vom Thumbnail-Server von libretro (`thumbnails.libretro.com`, der von RetroArch; die Anfrage nennt nur das Spiel), einmal in `art/` im Datenordner geladen. Ohne beides zeigt die Karte einen schlichten Hintergrund; Aktualisieren lädt die Bilder neu. Schmale Fenster (ein Tablet im Hochformat) zeigen die Seitenleiste als Symbolleiste; die Schaltfläche neben dem Logo schiebt sie weg (Vollbildmodus, gemerkt), sodass nur das Logo und diese Schaltfläche bleiben, die sie zurückholt, und die Bibliothek die ganze Breite nutzt. `art.rs`.

**Controller.** Der Launcher lässt sich mit einem Controller (oder den Pfeiltasten) bedienen: Steuerkreuz oder linker Stick springen zum nächsten Bedienelement in dieser Richtung, A betätigt es, B schließt ein Menü oder geht zurück zur Bibliothek (die Zurück-Taste von Android tut dasselbe und verlässt die App nur aus der Bibliothek). Eine Spielkarte ist ein einziger Halt: A spielt das Spiel (bzw. öffnet seine Seite, wenn es hier nicht starten kann), X öffnet seine Seite. Sobald eine Controller-Taste (oder eine Pfeiltaste) gedrückt wird, wird jedes Bedienelement auf dieselbe Weise hervorgehoben, ohne Fokusrahmen: Das fokussierte bleibt in voller Stärke und wird etwas größer, die anderen auf der Seite oder in der Seitenleiste verblassen, bis zur nächsten Berührung oder zum nächsten Klick. Das fokussierte Element wird beim Scrollen in der Mitte der Seite gehalten; nach oben oder unten ohne weiteres Element in dieser Richtung scrollt die Seite; ein Controller schaltet den Launcher in den Vollbildmodus (einmal pro Sitzung); das Menü erscheint dann kurz über der Seite: Nach links vom äußersten linken Element der Seite oder Y öffnet es und wechselt hinein, und zurück zur Seite (rechts, B, Y oder eine Seite wählen) blendet es wieder aus. Die Menü-Schaltfläche neben dem Logo, mit dem Steuerkreuz erreichbar, hält es offen. Während ein Spiel läuft oder der Launcher nicht das fokussierte Fenster ist, ignoriert er Controller: Die Gamepad API meldet Tastendrücke auch an ein Fenster im Hintergrund ([#18](https://github.com/PabloVSouza/typex2-recomp/issues/18)). `useControllerNav.ts`, `spatialNav.ts`. Unter Android fordert der Launcher die schnellste Bildwiederholrate des Displays an (90 Hz auf dem Test-Tablet), die Spiele behalten 60.

**Updates.** Der Launcher fragt GitHub beim Start und alle sechs Stunden nach dem neuesten Release (Einstellungen → Allgemein → Updates schaltet das ab; Jetzt prüfen funktioniert in beiden Fällen). Ein neueres zeigt ein Banner mit seinen Notizen (Markdown ohne HTML oder Bilder) und einer Schaltfläche zu seiner Release-Seite; der Launcher lädt und installiert nichts. Ein Release-Candidate-Build (sein Tag als `X2_RELEASE_TAG` von `release.yml` eingebaut) erfährt auch von neueren Kandidaten. `updates.rs`.

**Discord.** Während ein Spiel auf dem Desktop läuft, zeigt das Discord-Profil „Spielt Type X2 Recomp“ mit dem Titel des Spiels und der Spielzeit, wenn die Discord-Desktop-App läuft (Rich Presence über ihre lokale IPC, `runtime/src/discord.c`; nichts geht anderswohin). Einstellungen → Allgemein → Spiel auf Discord anzeigen schaltet es ab (`X2_DISCORD=0` in den Einstellungen jedes Spiels).

## Wie ein Spiel gebaut wird {#how-a-game-is-built}

1. **Generieren:** `x2recomp` macht aus der ausführbaren Datei C-Code im
   Datenordner des Launchers (`work/games/<id>/gen`). Dieser Schritt wird nur wiederholt, wenn sich die
   ausführbare Datei oder das Kit ändert. Die Identität des Kits ist die Recompiler-Binärdatei
   plus `recomp.h`.
2. **Für diesen Computer:** Der generierte C-Code wird mit den Flags kompiliert, die CMake
   für generierten Code verwendet, und dann zu einer Bibliothek gelinkt (`game.dylib` /
   `.so`). `x2-player`, die als Programmdatei gebaute Runtime, lädt sie mit
   `--game-lib`:
   - Die Bibliothek exportiert ein Symbol, `x2_game_tables`: die generierten Tabellen
     unter neuen Namen, wie es die Multi-Game-Builds tun.
   - Unter macOS wird sie als Bundle gegen `x2-player` gelinkt, sodass Runtime-Symbole
     (einschließlich Thread-Locals) beim Linken an den Player gebunden werden.
   - KOF '98 UM braucht auf einem M3 Pro etwa 7 Sekunden zum Kompilieren, und seine Frames
     sind pixelidentisch mit denen der CMake-Programmdatei.
3. **Exporte:** der eigene CMake-Build des Projekts über den generierten Code
   (`-DX2_GAMES_DIR`, `-DX2_GAMES`). Für Android verwendet er die NDK-Toolchain.

### Ohne den Launcher spielen {#playing-without-the-launcher}

Sobald ein Spiel gebaut ist, kann ein Frontend oder ein Automat es ohne das Fenster des Launchers starten:

```
x2-player "<game folder>"
```

**Einstellungen → Allgemein → Zum PATH hinzufügen** macht `x2-player` in jedem neuen Terminal zu einem Befehl (`player_path.rs`); dieselbe Schaltfläche entfernt ihn wieder:

- **macOS und Linux:** Ein Skript `~/.local/bin/x2-player` startet den Player der App. Unter macOS, wo dieser Ordner standardmäßig nicht im PATH liegt, fügt eine markierte Zeile in `~/.zprofile` ihn hinzu.
- **AppImage:** Das Skript startet die AppImage-Datei mit `--x2-player`. Das AppImage wird bei jedem Start unter einem neuen Pfad eingehängt, daher übergibt der Launcher von dort an seinen eigenen Player.
- **Windows:** Der Ordner `bin` des Kits kommt in den Path des Benutzers.

Beim Entfernen wird nur entfernt, was die Markierung des Launchers trägt. Bei jedem Start wird das Skript erneut auf die App ausgerichtet, falls sie verschoben wurde. Ohne die Schaltfläche liegt der Player im Ordner `kit/bin` der App (macOS: `/Applications/Type X Recomp.app/Contents/Resources/kit/bin/x2-player`).

Nur mit dem Ordner gestartet, sucht der Player im Datenordner des Launchers:

- **Bibliothek:** Er erkennt das Spiel an der `game.exe` des Ordners, so wie der Launcher, und lädt die dafür gebaute Bibliothek (`work/games/<id>/lib/`).
- **Einstellungen:** Er übernimmt die Einstellungen des Spiels aus `work/games/<id>/x2.env`. Der Launcher schreibt diese Datei bei jeder Änderung der Einstellungen (`recomp::write_player_env`) und beim Start für Einstellungen, die vor 0.9.1 gespeichert wurden.
- **Reihenfolge:** Bereits in der Umgebung gesetzte Variablen haben Vorrang vor dieser Datei. Die eigene `x2.env` des Spielordners wird danach angewendet.

Der Player findet den Datenordner auf dieselbe Weise wie der Launcher (unten); `--data <folder>` nennt einen anderen. Der Launcher selbst startet den Player weiterhin mit `--game-lib` und übergibt die Einstellungen direkt.

### Der Datenordner {#the-data-folder}

Der Launcher bewahrt seine Einstellungen (`config.json`), Spiel-Builds (`work/`), Exporte, heruntergeladene Werkzeuge und Coverbilder in einem Ordner auf. Der Launcher und `x2-player` suchen ihn in dieser Reihenfolge (`datadir.rs`, `data_dir()` in `runtime/src/main.c`):

1. **`X2_DATA`**, falls gesetzt.
2. **Portabel:** Eine Datei `portable.txt` neben der App hält alles in `data/` daneben. Unter Windows ist das der Ordner des Launchers (neben `Type X Recomp.exe`, an einem beschreibbaren Ort installiert; das `x64-portable.zip` jedes Releases kommt so, ohne Installer und ohne Einträge in der Registry oder unter Programme hinzufügen oder entfernen); unter Linux der Ordner der AppImage-Datei. Der Player in `kit\bin` der App prüft zwei Ordner höher.
3. **Ein im Launcher gewählter Ordner:** Einstellungen → Allgemein → Datenordner → **Ändern…** verschiebt die eigenen Elemente des Launchers dorthin (auf ein anderes Laufwerk: kopiert, dann entfernt), löscht `work/build` (CMake-Build-Ordner speichern ihren Pfad; Exporte bauen ihn neu), schreibt den Pfad des Ordners in `data-folder.txt` im Standardordner und startet den Launcher neu. Das Ziel muss leer sein oder bereits Daten eines Launchers enthalten (`config.json`): Dann wird nichts verschoben und der Launcher wechselt dorthin, so bekommt ein neu installiertes Betriebssystem alles zurück. **Standard verwenden** verschiebt alles zurück. Fehlt der gewählte Ordner (ein nicht angeschlossenes Laufwerk), wird der Standardordner verwendet, bis er wieder da ist.
4. **Der Standard:** `~/Library/Application Support/io.github.typex2-recomp.launcher` unter macOS, `%APPDATA%\io.github.typex2-recomp.launcher` unter Windows und `~/.local/share/io.github.typex2-recomp.launcher` unter Linux (`$XDG_DATA_HOME`, falls gesetzt).

Im portablen Modus oder mit `X2_DATA` zeigt Info, was den Ordner festgelegt hat, und bietet keine Schaltfläche Ändern an. Android bewahrt seine Daten in der App auf.

### Entschlüsselungsschlüssel {#decryption-keys}

Einige NESiCAxLive-Spiele verschlüsseln Datendateien (TXAC). Auf einem Automaten entschlüsselt
Taitos Kryptodienst sie mit einem RSA-Schlüssel, den der Automat besitzt, deshalb fehlt er in Dumps des
Spielordners meist; die Runtime erledigt die Arbeit des Dienstes mit dem Schlüssel in
`<game>/TypeXmulti/txac/*.key`. Wenn ein Spiel, das einen braucht (Persona 4 Arena),
gebaut oder exportiert wird und sein Ordner keinen Schlüssel hat, lädt der Launcher die öffentliche
Quelle von OpenParrot auf einem festgelegten Commit herunter, entnimmt ihr den Schlüssel des Spiels, prüft ihn gegen
den in `keys.rs` gespeicherten SHA-256 und schreibt ihn in diesen Ordner. Das Projekt
selbst enthält keine Schlüssel. Kopieren Sie den ganzen Spielordner, einschließlich `TypeXmulti`, auf ein
Android-Gerät.

## RetroArch auf einem Computer {#retroarch-on-a-computer}

Der Core enthält keine Spiele, bis Sie ihn bauen: Er ist kein Emulator, der
beliebige `game.exe` liest, sondern der rekompilierte Code der beim Export gewählten Spiele.

1. Fügen Sie im Launcher Ihre Spielordner hinzu (nur unterstützte Spiele können
   gewählt werden; die anderen werden als *Noch nicht unterstützt* aufgeführt).
2. Export → **RetroArch-Core für diesen Computer**, die Spiele wählen.
3. Kopieren Sie `typex2_libretro.dll` (Windows), `.so` (Linux) oder `.dylib` (macOS)
   in den Ordner `cores` von RetroArch und `typex2_libretro.info` in seinen
   Ordner `info`.
4. In RetroArch: Load Core → *Taito - Type X2 (Type X2 recomp)*, dann Load
   Content → die `game.exe` des Spiels (`launcher.exe` bei KOF '98 UM). Der Core
   erkennt das Spiel daran und führt den Code dieses Spiels aus.

Unter Linux und Windows zeichnet der Core mit Vulkan, wenn der Videotreiber von RetroArch `vulkan` ist
(RetroArch wechselt selbst dorthin, wenn Driver Switching aktiv ist), und sonst mit OpenGL;
die Core-Option Renderer wählt OpenGL. Unter macOS verwendet er OpenGL (`glcore`).

Um später ein Spiel hinzuzufügen, exportieren Sie den Core erneut mit diesem Spiel. Auf Computern ist der Core
bisher ungetestet (Entwicklung und Tests finden mit dem Android-Core statt).

## Build-Tools, im Launcher verwahrt {#build-tools-kept-inside-the-launcher}

Der Launcher lädt festgelegte Versionen in seinen eigenen Ordner `tools/` herunter, prüft
sie gegen ihre veröffentlichten Prüfsummen und entfernt sie mit einem Klick. Builds
laufen dann nur mit diesen Werkzeugen und den Basisordnern des Betriebssystems im `PATH`.

| Werkzeug | Version | Wofür | Quelle der Prüfsumme |
|---|---|---|---|
| LLVM clang + ld64.lld (macOS arm64) | 23.1.4, abgespeckt | Spielen auf diesem Computer | SHA-256, festgelegt |
| CMake | 4.5.0 | Exporte | SHA-256 aus dem GitHub-Release |
| Ninja | 1.13.2 | Exporte | SHA-256 aus dem GitHub-Release |
| Android NDK | r30 | Android-Exporte | SHA-1 aus dem SDK-Repository-Manifest von Google |
| Android-Platform-Tools (adb) | 37.0.3 | Exporte an ein Gerät senden | SHA-1 aus dem SDK-Repository-Manifest von Google |

Google baut manchmal eine Datei unter demselben Namen neu (platform-tools 37.0.3 am
2026-11-16). Passt ein Google-Download nicht zu seinem festgelegten Wert, liest der Launcher das
Manifest (`repository2-3.xml` auf dl.google.com) und akzeptiert die Datei, wenn sie zum
dort aufgeführten SHA-1 passt. `cargo test -- --ignored` in `launcher/src-tauri` prüft die
festgelegten Werte gegen das aktuelle Manifest.

Der heruntergeladene clang hat kein SDK des Betriebssystems:
- Generierter Code kompiliert gegen die eigenen Header von clang plus kleine Ersatzdateien für
  `math.h` und `string.h` (`runtime/include/sdkless/`).
- Die Funktionen der C-Bibliothek werden nachgeschlagen, wenn der Player das Spiel lädt.

Ohne Downloads werden bereits installierte Werkzeuge verwendet (Xcode Command
Line Tools, CMake, Ninja, ein NDK im Android SDK). Unter Windows wird ein clang
im `PATH` nur verwendet, wenn er für MinGW baut, so wie `x2-player` gebaut wird; der eigene
Windows-clang von LLVM baut für MSVC, daher verlangt der Launcher stattdessen den Download.

## Was ein Release enthält {#what-a-release-contains}

Die App, `x2recomp`, `x2-player`, die Bibliotheken, gegen die diese beiden linken, und die
Runtime-Quellen, aus denen Exporte gebaut werden. `launcher/scripts/stage-kit.sh`
sammelt diese in `src-tauri/kit`.

Ein Release enthält keinen Spielcode und keine Spieldaten. Alles, was aus einem Spiel generiert wird,
bleibt im Datenordner des Launchers, abgesehen von den Exporten, die der Benutzer erstellt.

## Status {#status}

- **macOS (Apple Silicon):** verifiziert.
  - Bauen mit dem heruntergeladenen clang: KOF '98 UM.
  - Export des Android-RetroArch-Cores mit den heruntergeladenen CMake, Ninja und
    NDK.
- **Linux:** baut in der CI; ungetestet.
- **Windows:** baut in der CI und spielt Spiele mit `x2-player.exe`; bisher der Bericht
  eines Spielers (BlazBlue: Calamity Trigger,
  [#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)). Der RetroArch-Core
  für diesen Computer (`typex2_libretro.dll`) baut (bis 0.8.1 schlug sein Export unter
  Windows fehl); von uns noch nicht in RetroArch ausgeführt, weder mit OpenGL noch (seit dem Release nach 0.9.1)
  mit Vulkan.
- **Android:** Die App wird in der CI mit Tauri gebaut (`launcher/src-tauri/gen/android`); auf dem Gerät blendet sie Export und Build-Tools aus, und die Spielseite zeigt das Paket statt des Builds.

## Entwickeln {#developing}

```sh
cd launcher && npm install
npm run tauri dev       # uses the checkout's build/recompiler/x2recomp and build/x2-player
npm run dev             # the pages in a browser with mock data (#tools, #export, #game:kof13)
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> tools llvm
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> library "<game dir>"
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> scan "<folder>"
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> export android-retroarch "<game dir>"...
```

Vor dem Committen: `npm run check` (Typen, ESLint, Locales) und `npm run build`;
`cargo clippy` in `src-tauri`. Die CI führt die Frontend-Prüfungen aus.

### Konventionen im Frontend {#front-end-conventions}

ESLint (`eslint.config.js`) erzwingt, was es kann:

- **Eine Komponente pro Datei** (`react/no-multi-comp`); das von shadcn generierte
  `src/components/ui` ist ausgenommen.
- **Importe laufen über den Alias `@/`** (`src/`), nie über relative Pfade.
- **Jeder Ordner hat eine `index.ts`**, die seinen Inhalt exportiert. Code außerhalb eines
  Ordners importiert den Ordner (`@/components/common`, `@/hooks`, `@/lib`); Dateien
  darin importieren ihre Geschwister über den vollen Pfad (`@/pages/game/ActionRow`).
- **Ein Ordner enthält ein Feature und seine Teile:** `pages/<page>/` enthält die Seite und
  ihre Zeilen und Abschnitte, `components/sidebar` die Seitenleiste und ihre Einträge,
  `components/games` die Schaltfläche Bauen / Spielen und das Status-Badge.
- **State:** Backend-Daten über TanStack Query (`src/hooks`: `useAppState`,
  `useAction` für Befehle, `useEvents` für die Events des Backends); Client-State
  in Zustand-Stores (`src/stores`: die angezeigte Seite, der Fortschritt des Jobs und die
  Logs); Komponenten-State in `useState`.
- **Jeder Text kommt aus i18n** (`src/i18n/locales/*.json`, react-i18next).
  `en.json` ist die Referenz, und seine Schlüssel sind typisiert (`i18next.d.ts`), sodass ein
  fehlender Schlüssel ein Typfehler ist; eine fehlende Übersetzung fällt auf Englisch zurück.
  `scripts/check-locales.mjs` prüft jede Locale dagegen (Schlüssel, `{{values}}`
  und Tags). Namen, die das Backend sendet (Belegungen, Exportziele, Werkzeuge), werden
  über ihre ID in `src/lib/data/names.ts` übersetzt; die Fehlermeldungen des Backends sind
  englisch.
- **UI-Komponenten kommen von shadcn** (`npx shadcn@latest add <name>`, dann
  aus `src/components/ui/index.ts` exportieren).

Sprachen: Englisch, Spanisch, Französisch, Portugiesisch (Brasilien und Portugal), Deutsch,
Japanisch, Koreanisch und vereinfachtes Chinesisch. Die Sprache des Systems wird verwendet, außer
es wird in Info eine gewählt; eine neue Sprache ist eine Datei in `locales/` plus eine Zeile in
`LAUNCHER_LANGUAGES` (`src/i18n/i18n.ts`).
