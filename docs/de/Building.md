<!-- translated from docs/Building.md at 4f5b983 -->

# Aus dem Quellcode bauen

> **Übersetzung vom Stand 2026-12-18.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Building.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

Die meisten Spieler brauchen das nicht: Der [Launcher](Launcher.md) baut alles
aus einem Release. Diese Seite ist für die Entwicklung gedacht: den Recompiler,
die Runtime und die Spiele aus einem Checkout gebaut.

## Desktop (macOS, Linux, Windows) {#desktop-macos-linux-windows}

Der Recompiler und seine Werkzeuge sind in Rust: Installieren Sie es zuerst mit [rustup](https://rustup.rs)
(stable), auf jedem System. CMake ruft für sie cargo auf, daher baut `cmake --build`
alles wie bisher; `cargo build --release` im Wurzelverzeichnis des Checkouts
baut nur die Rust-Programme (nach `target/`).

macOS:

```sh
brew install sdl3 ffmpeg ninja pkg-config     # unicorn too, for tools/lifttest
cmake -S . -B build -G Ninja
cmake --build build --target x2recomp
build/recompiler/x2recomp "<game dir>/game.exe" games/kof12/gen
cmake -S . -B build && cmake --build build
```

Linux (Ubuntu 24.04; andere Distributionen brauchen dieselben Pakete): Die
Paketliste steht im `linux`-Job in
[`.github/workflows/ci.yml`](../../.github/workflows/ci.yml). SDL3 wird aus dem
festgelegten Release gebaut, wenn das System keines hat.

Windows: die CLANG64-Umgebung von MSYS2 mit den Paketen, die im `windows`-Job
derselben Datei aufgeführt sind, und die MSVC-Toolchain von rustup (CMake findet
`cargo` in `%USERPROFILE%\.cargo\bin`). Die Windows-Portierung baut in der CI, hat
aber noch kein Spiel ausgeführt.

Die Spiele werden nach `games/<id>/gen` rekompiliert: `kof12`, `kof13`,
`kof13cl` (XIII Climax), `kof98um`, `kofmira`, `ssf4ae`, `bbcs`, `bbct`
(BlazBlue Continuum Shift / Calamity Trigger). KOF '98 UM startet über
`launcher.exe`: Geben Sie x2recomp diese Datei; die Runtime findet beide
Namen. Generierter Code wird nie committet (es ist der Code des Spiels).

Der Build erzeugt `build/x2-<game>` für jedes `games/<game>/gen`, den
RetroArch-Core `build/typex2_libretro.dylib` / `.so` (`-DX2_LIBRETRO=OFF` /
`-DX2_STANDALONE=OFF`, um einen davon auszulassen) und `build/x2-player`, den
Host des Launchers (`x2-player <game dir> --game-lib <library>`).
`-DX2_GAMES_DIR=<folder>` nimmt den generierten Code aus einem anderen Ordner
als `games/`. `-DX2_GEN_LTO=ON` baut den generierten Code mit ThinLTO (der
Standard auf Android, wo es 10-30 % der Zeit des Spiel-Threads spart). Der
LTO-Link jedes Spiels belegt alle Kerne und mehrere GB, deshalb laufen die
Links nacheinander.

Die Musik von Chaos Breaker ist MIDI: Sein Build bettet eine General-MIDI-SoundFont
ein (GeneralUser GS, 32 MB), die CMake einmalig nach `build/soundfont`
herunterlädt und gegen ihren SHA-256 prüft. `-DX2_SOUNDFONT_FILE=<GeneralUser-GS.sf2>`
verwendet stattdessen eine lokale Kopie (Offline-Builds).

Renderer: Metal auf macOS, Vulkan auf Linux und Windows (mit OpenGL als
Fallback); `X2_RENDERER=gl` wählt überall OpenGL. Der RetroArch-Core zeichnet
mit Vulkan, wenn der Videotreiber von RetroArch `vulkan` ist (Android, Linux,
Windows; er übernimmt die Vulkan-Funktionen von RetroArch und linkt keine
Vulkan-Bibliothek, `-DX2_CORE_VULKAN=OFF` lässt das weg), sonst mit OpenGL;
auf macOS nur mit OpenGL.

## Ausführen {#running}

```sh
build/x2-kof12 "<KOF XII folder>"     # -f fullscreen, -v / -vv / -vvv logs
build/tools/retro_host build/typex2_libretro.dylib "<game folder>"   # the core, without RetroArch
```

Tasten, Gamepads und Tastenbelegungen: [Steuerung](Controls.md). Umgebungs-Switches
für Logs, Aufnahmen und Experimente: [Debugging](Debugging.md#switches).

Der Desktop-RetroArch-Core: Kopieren Sie ihn und
[`tools/libretro/typex2_libretro.info`](../../tools/libretro/typex2_libretro.info)
in den Cores-Ordner von RetroArch.

## Android {#android}

[Android und RetroArch](Android-and-RetroArch.md#building): die Build-Tools von
NDK und SDK, kein Gradle; ein APK für alle Spiele, dazu der RetroArch-Core.

## Werkzeuge (`tools/`) {#tools-tools}

- `arc`: `gamediskimg.arc` entpacken.
- `kofarc`: `media.kof` von KOF XIII auflisten und entpacken, wobei
  TXAC-Einträge mit dem Schlüssel `TypeXmulti/txac` des Spiels entschlüsselt
  werden.
- `lifttest`: Differenztest des Lifters gegen Unicorn (über pkg-config
  installiert). Erzeugen Sie seine Tests aus einem Spiel, dann bauen und starten Sie ihn:
  `build/recompiler/x2recomp <game.exe> build/lifttest/tests.c`,
  `cmake -S . -B build && cmake --build build --target lifttest`,
  `build/tools/lifttest <game.exe> [trials] [filter]`.
- `fxdump`: die kompilierten D3DX-Effekte in einer Datei auflisten (z. B. in
  einer `game.exe`).
- `shadertest`: einen Ordner mit gedumpten Shadern offline übersetzen
  ([Debugging](Debugging.md#switches), `X2_SHADER_DUMP`).
- `retro_host`: ein minimales libretro-Frontend zum Testen des Cores;
  `--next <game folder>` (wiederholbar) schließt und öffnet den Core zwischen
  Spielen erneut, wie RetroArch es tut, um den Spielwechsel zu testen;
  `--reset N,M` ruft Restart in diesen Frames auf; `--state s600,l900`
  speichert und lädt einen Zustand; `--option K=V` / `--option-at N:K=V`
  ändern eine Core-Option wie das Menü; `--touch F1-F2:x,y` hält eine
  Berührung (Bruchteile des Bildes) zwischen diesen Frames.
- `android/` (APK-Paketierung, FFmpeg-Cross-Build), `es-de/`
  (ES-DE-Systemdateien), `libretro/` (die Info-Datei des Cores), `version.sh`,
  `lint.sh`.

Der Launcher: [Launcher → Entwicklung](Launcher.md#developing). Eine App im
Release-Stil mit ihrem Kit: `launcher/scripts/stage-kit.sh && cd launcher && npx tauri build --config src-tauri/tauri.release.conf.json`.

## Mitwirken {#contributing}

Beiträge sind willkommen: [Mitwirken](Contributing.md) erklärt, wie man einen einreicht, was ein Pull Request vor dem Öffnen erfüllen muss und warum das besser ist, als einen Fork zu pflegen.

Agenten und Menschen: Lesen Sie [`CLAUDE.md`](../../CLAUDE.md) (auch `AGENTS.md`)
für die Projektregeln. Der Stil ist `.clang-format`, nur auf neue und
geänderte Zeilen angewendet (`tools/lint.sh format`, `tools/lint.sh fix`);
Prüfungen zur Fehlersuche sind `.clang-tidy` (`tools/lint.sh tidy` nach dem
Konfigurieren von `build/`); Editoren folgen `.editorconfig`. Die CI baut
Linux, macOS und Windows für jeden Release-Tag (oder von Hand: Actions → CI →
Run workflow).

## Versionen und Releases {#versions-and-releases}

`tools/version.sh` hält eine einzige Version in jeder Datei, die eine enthält
(die CI prüft, dass sie übereinstimmen). Ein Release: `tools/version.sh set X.Y.Z`,
ein datierter Abschnitt in [`CHANGELOG.md`](../../CHANGELOG.md), ein Commit,
dann `git tag vX.Y.Z` und den Tag pushen.
[`.github/workflows/release.yml`](../../.github/workflows/release.yml) prüft den
Tag gegen die Version, baut den Launcher für macOS, Linux und Windows und
veröffentlicht das Release mit dem Changelog-Abschnitt als Release Notes.
`vX.Y.Z-rc.N`-Tags erzeugen Pre-Releases. Danach postet
`tools/discord_release.sh` es im Kanal #releases des Discord-Servers (das
Secret `DISCORD_RELEASES_WEBHOOK`): die Zusammenfassung, What's new (ein
Aufzählungspunkt pro `**Label:**`-Absatz oder -Liste) und Known issues aus
demselben Abschnitt. `DRY_RUN=1 tools/discord_release.sh vX.Y.Z` zeigt den
Post an; `gh workflow run discord-release.yml -f tag=vX.Y.Z` postet ihn
erneut.
