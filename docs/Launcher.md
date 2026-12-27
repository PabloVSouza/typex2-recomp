# Launcher

![The launcher's library on a Mac](images/launcher-library.jpg)

The launcher is a desktop app for macOS, Linux and Windows, and the Type X2
app on Android. On a computer it turns the games you own into native builds,
without a terminal:

- **for this computer**, to play them from the launcher;
- **for other platforms**: the RetroArch core for Android, game packs for
  the Android app, or the RetroArch core for this computer.

On Android it plays them: the library comes from ES-DE's ROMs folder and each
game's code from its pack ([Android and RetroArch](Android-and-RetroArch.md#the-app)).

It is a Tauri app (Rust back end, React front end) in `launcher/`.

## What it does

| Page | |
|---|---|
| Library | Add game folders, or scan a folder that holds several (searched 4 levels deep; hidden folders skipped; each game's first copy counts). A game is recognised from its `game.exe` / `launcher.exe` (PE image size and entry point), so the folder's name does not matter. Games not supported yet are listed too, under their folder's name, as *Not supported yet*. |
| Settings | Tabs. **General:** the language, updates (below), the data folder with **Change…** ([The data folder](#the-data-folder)) and **Add to PATH**, which puts `x2-player` on the user's PATH ([Playing without the launcher](#playing-without-the-launcher)). **Build** (desktop): build jobs and the Android NDK. **Controllers:** controls for every game (`pages/settings/ControlsSettings.tsx`, saved as `Controls` in `config.json`): each player's controller (`device`, `device2`: a controller by name as `x2-player --list-pads` gives it, or the keyboard; written as `X2_PLAYER1` / `X2_PLAYER2` for every game), button names, the layout (a controller with the game's default, or an arcade stick: 4 in a row, 3 + 3, 4 + 4, 4 + 4 with L1 / L2 leading, `STICK_PRESETS`; set for every kind of game at once, the drawing follows it: `art`, `art2`), a layout per kind of game (`games::family`: kof, sf4, bb; `pads`, and `pads2` when player 2 has their own, `own2`) and the keyboard (`keys`, drawn on a keyboard per player, `KeyboardMap`). A game follows it unless it has controls of its own (`GameSettings::own_controls`; unset in older settings: its own if a layout or keys were set); `GameSettings::resolved` gives what it runs with, written to its `x2.env` with a first line (`FROM_CONTROLS`) that keeps a game following when Android reads the file back. Saving the page rewrites every game that follows it. Customized games are listed, each can follow again. |
| Game | Build or rebuild for this computer, Play / Stop, display options (full screen, vsync, FPS counter, render scale, the resolution for games with an SD mode, the aspect ratio, the full-screen display mode for a CRT; on Android the touch pad and its buttons: this project's layout, Neo Geo or custom, two rows of four, saved as `X2_TOUCH_BUTTONS`), the controller layout (presets per game; a drawing of the player's controller or arcade stick (4 in a row, 3 + 3, 4 + 4, 4 + 4 with L1 / L2 leading: `STICK_ROWS` in `padArt.ts`, which also holds each game family's layout per stick, applied by *Use this game's layout*), a drawn controller with what each button does in the game, held buttons lit, where clicking a button picks its action; in a narrow page, phones and tablets upright, the pad alone with a list of its buttons under it; or action by action: Assign, then press the controller button; saved as an `X2_PAD` line. Button names follow the connected controller: Xbox or PlayStation, told apart by the Gamepad API's name (`padKind` in `gamepad.ts`), or chosen by hand and remembered; with no controller seen, both are shown. On Android the app passes every controller button and trigger to the page itself, so sticks Android doesn't know, whose L2 / R2 are triggers, can be assigned too), on the desktop, in a Keyboard tab beside the controller, the keys of both players (click a key, press the new one; saved as `X2_KEYS` with the entries that differ from the defaults; the arrow keys reach the capture, not the page navigation), log detail and extra `X2_*` switches. |
| Export | Pick a target and games; the result lands in the launcher's `exports/<target>/` folder. An Android export can go straight to a connected device (USB debugging, or wireless debugging paired with `adb`): **Send to device** puts game packs in the Type X2 app's folder (it installs them when it opens), or copies the core to `RetroArch/downloads/` for RetroArch's *Install or Restore a Core*. |
| Build tools | What building needs, where each tool comes from, downloads and their removal. Android's platform tools (`adb`, for Send to device) download here too, or come from the Android SDK. |
| Log | The game's output and the build tools' output. **Report a problem** copies a report (launcher version, system, each game's build state, the last 200 lines of both logs; home folders shown as `~`) and opens a new GitHub issue to paste it into. |
| About | What the launcher is: the no-piracy policy ([Policy](Policy.md)), optional links to support the project (the same as `.github/FUNDING.yml`), and the installation (version, kit). Its settings are on the Settings page. |

**Game art.** The library cards and the game page show art for each game: the user's own ES-DE scraped media first (fanart, screenshots, title screens, miximages, then covers, named after the game's folder, in ES-DE's media folder: `~/ES-DE/downloaded_media`, `/storage/emulated/0/ES-DE/downloaded_media` on Android, or the MediaDirectory set in ES-DE), else the image of the game's console port on libretro's thumbnail server (`thumbnails.libretro.com`, RetroArch's; the request names only the game), fetched once into the data folder's `art/`. Without either the card shows a plain background; Refresh reloads the art. Narrow windows (a tablet held upright) show the sidebar as an icon rail; the button by the logo slides it away (full-screen mode, remembered), leaving the logo and that button, which brings it back, and the library takes the width. `art.rs`.

**Controllers.** The launcher can be used with a controller (or the arrow keys): the d-pad or the left stick moves to the nearest control that way, A presses it, B closes a menu or goes back to the library (Android's Back does the same, and only leaves the app from the library). A game card is one stop: A plays the game (its page when it cannot start here), X opens its page. Once a controller button (or an arrow key) is pressed, every control is highlighted the same way, without a focus outline: the focused one stays at full strength and grows slightly, the others in the page or the sidebar fade, until the next touch or click. The focused control is kept in the middle of the page as it scrolls; up or down with no control further that way scrolls the page; A controller puts the launcher in full-screen mode (once per session); the menu then shows over the page for a moment: left from the page's leftmost control or Y opens it and moves into it, and going back to the page (right, B, Y or choosing a page) hides it again. The menu button by the logo, reachable with the d-pad, keeps it open. While a game runs, or while the launcher is not the focused window, it ignores controllers: the Gamepad API reports presses to a window in the background too ([#18](https://github.com/PabloVSouza/typex2-recomp/issues/18)). `useControllerNav.ts`, `spatialNav.ts`. On Android the launcher asks for the display's fastest refresh rate (90 Hz on the test tablet), the games keep 60.

**Updates.** The launcher asks GitHub for the latest release at start and every six hours (Settings → General → Updates turns that off; Check now works either way). A newer one shows a banner with its notes (Markdown without HTML or images) and **Download**, which has the browser download this system's file of the release (macOS: the `.dmg`; Windows: the setup `.exe`, or the portable zip when `portable.txt` sits beside the launcher; Linux: the AppImage when running from one or without dpkg, else the `.deb`; Android: the APK). The file name is made in Rust, never by the web view, and is offered only when the release lists it (older candidates named their files differently); otherwise the button opens the release page. The launcher itself downloads and installs nothing. A release-candidate build (its tag baked in as `X2_RELEASE_TAG` by `release.yml`) also learns of newer candidates. `updates.rs`.

**Discord.** While a game runs on the desktop, the player's Discord profile shows "Playing Type X2 Recomp" with the game's title and the time played, when the Discord desktop app is running (Rich Presence over its local IPC, `runtime/src/discord.c`; nothing goes anywhere else). Settings → General → Show the game on Discord turns it off (`X2_DISCORD=0` in each game's settings).

## How a game is built

1. **Generate:** `x2recomp` turns the executable into C in the launcher's
   data folder (`work/games/<id>/gen`). This step is redone only when the
   executable or the kit changes. The kit's identity is the recompiler
   binary plus `recomp.h`.
2. **For this computer:** the generated C is compiled with the flags CMake
   uses for generated code, then linked into one library (`game.dylib` /
   `.so`). `x2-player`, the runtime built as an executable, loads it with
   `--game-lib`:
   - The library exports one symbol, `x2_game_tables`: the generated tables
     under new names, as the multi-game builds do.
   - On macOS it is linked as a bundle against `x2-player`, so runtime symbols
     (thread-locals included) bind to the player at link time.
   - KOF '98 UM takes about 7 seconds to compile on an M3 Pro, and its frames
     are pixel-identical to the CMake executable's.
3. **Exports:** the project's own CMake build over the generated code
   (`-DX2_GAMES_DIR`, `-DX2_GAMES`). For Android it uses the NDK toolchain.

### Playing without the launcher

Once a game is built, a front end or a cabinet can start it without the launcher's window:

```
x2-player "<game folder>"
```

**Settings → General → Add to PATH** makes `x2-player` a command in any new terminal (`player_path.rs`); the same button removes it:

- **macOS and Linux:** a script `~/.local/bin/x2-player` runs the app's player. On macOS, where that folder is not on PATH by default, a marked line in `~/.zprofile` adds it.
- **AppImage:** the script runs the AppImage file with `--x2-player`. The AppImage mounts at a new path on every start, so the launcher hands over to its own player from there.
- **Windows:** the kit's `bin` folder goes on the user's Path.

Removing takes away only what carries the launcher's mark. At each start the script is pointed at the app again, in case it moved. Without the button, the player is in the app's `kit/bin` folder (macOS: `/Applications/Type X Recomp.app/Contents/Resources/kit/bin/x2-player`).

Started with only the folder, the player looks in the launcher's data folder:

- **Library:** it identifies the game from the folder's `game.exe`, the way the launcher does, and loads the library built for it (`work/games/<id>/lib/`).
- **Settings:** it applies the game's settings from `work/games/<id>/x2.env`. The launcher writes that file whenever the settings change (`recomp::write_player_env`), and at start for settings saved before 0.9.1.
- **Order:** variables already set in the environment win over that file. The game folder's own `x2.env` is applied after it.

The player finds the data folder the way the launcher does (below); `--data <folder>` names another one. The launcher itself still starts the player with `--game-lib` and passes the settings directly.

### The data folder

The launcher keeps its settings (`config.json`), game builds (`work/`), exports, downloaded tools and cover art in one folder. The launcher and `x2-player` look for it in this order (`datadir.rs`, `data_dir()` in `runtime/src/main.c`):

1. **`X2_DATA`**, if set.
2. **Portable:** a file `portable.txt` next to the app keeps everything in `data/` beside it. On Windows that is the launcher's folder (next to `Type X Recomp.exe`, installed somewhere writable; the release's `x64-portable.zip` comes that way, with no installer and nothing in the registry or in Add or remove programs); on Linux, the AppImage file's folder. The player, in the app's `kit\bin`, checks two folders up.
3. **A folder chosen in the launcher:** Settings → General → Data folder → **Change…** moves the launcher's own items there (on another drive: copied, then removed), deletes `work/build` (CMake build folders record their path; exports rebuild it), writes the folder's path into `data-folder.txt` in the default folder and restarts the launcher. The target must be empty, or already hold a launcher's data (`config.json`): then nothing moves and the launcher switches to it, which is how a reinstalled OS gets everything back. **Use default** moves it all back. If the chosen folder is missing (a drive not plugged in), the default one is used until it is back.
4. **The default:** `~/Library/Application Support/io.github.typex2-recomp.launcher` on macOS, `%APPDATA%\io.github.typex2-recomp.launcher` on Windows and `~/.local/share/io.github.typex2-recomp.launcher` on Linux (`$XDG_DATA_HOME` if set).

With portable mode or `X2_DATA`, About shows what set the folder and offers no Change button. Android keeps its data in the app.

### Decryption keys

Some NESiCAxLive games encrypt data files (TXAC). On a cabinet, Taito's crypto
service unwraps them with an RSA key the cabinet holds, so dumps of the game
folder usually lack it; the runtime does the service's work with the key in
`<game>/TypeXmulti/txac/*.key`. When a game that needs one (Persona 4 Arena) is
built or exported and its folder has no key, the launcher downloads OpenParrot's
public source at a pinned commit, takes the game's key from it, checks it against
the SHA-256 stored in `keys.rs`, and writes it into that folder. The project
itself contains no keys. Copy the whole game folder, `TypeXmulti` included, to an
Android device.

## RetroArch on a computer

The core holds no games until you build it: it is not an emulator that reads
any `game.exe`, but the recompiled code of the games chosen at export.

1. In the launcher, add your game folders (only supported games can be
   chosen; the others are listed as *Not supported yet*).
2. Export → **RetroArch core for this computer**, pick the games.
3. Copy `typex2_libretro.dll` (Windows), `.so` (Linux) or `.dylib` (macOS)
   into RetroArch's `cores` folder, and `typex2_libretro.info` into its
   `info` folder.
4. In RetroArch, Load Core → *Taito - Type X2 (Type X2 recomp)*, then Load
   Content → the game's `game.exe` (`launcher.exe` for KOF '98 UM). The core
   recognises the game from it and runs that game's code.

On Linux and Windows the core draws with Vulkan when RetroArch's video driver is `vulkan`
(RetroArch switches to it by itself when driver switching is on) and with OpenGL otherwise;
the core option Renderer picks OpenGL. On macOS it uses OpenGL (`glcore`).

To add a game later, export the core again with it. On computers the core is
untested so far (development and testing happen with the Android core).

## Build tools, kept inside the launcher

The launcher downloads pinned versions into its own `tools/` folder, checks
them against their published checksums, and removes them in one click. Builds
then run with only those tools and the OS's base folders on `PATH`.

| Tool | Version | For | Checksum source |
|---|---|---|---|
| LLVM clang + ld64.lld (macOS arm64) | 23.1.4, trimmed | Playing on this computer | SHA-256, pinned |
| CMake | 4.5.0 | Exports | SHA-256 from the GitHub release |
| Ninja | 1.13.2 | Exports | SHA-256 from the GitHub release |
| Android NDK | r30 | Android exports | SHA-1 from Google's SDK repository manifest |
| Android platform tools (adb) | 37.0.3 | Sending exports to a device | SHA-1 from Google's SDK repository manifest |

Google sometimes rebuilds a file under the same name (platform-tools 37.0.3 on
2026-11-16). When a Google download doesn't match its pin, the launcher reads the
manifest (`repository2-3.xml` on dl.google.com) and accepts the file if it matches
the SHA-1 listed there. `cargo test -- --ignored` in `launcher/src-tauri` checks the
pins against the live manifest.

The downloaded clang has no OS SDK:
- Generated code compiles against clang's own headers plus small stand-ins for
  `math.h` and `string.h` (`runtime/include/sdkless/`).
- The C library's functions are looked up when the player loads the game.

Without downloads, tools already installed are used instead (Xcode Command
Line Tools, CMake, Ninja, an NDK found under the Android SDK). On Windows a clang
on `PATH` is used only if it builds for MinGW, as `x2-player` is built; LLVM's own
Windows clang builds for MSVC, so the launcher asks for the download instead.

## What a release contains

The app, `x2recomp`, `x2-player`, the libraries those two link, and the
runtime sources that exports build from. `launcher/scripts/stage-kit.sh`
gathers these into `src-tauri/kit`.

A release contains no game code or data. Everything generated from a game
stays in the launcher's data folder, apart from the exports the user makes.

## Status

- **macOS (Apple Silicon):** verified.
  - Building with the downloaded clang: KOF '98 UM.
  - Exporting the Android RetroArch core with the downloaded CMake, Ninja and
    NDK.
- **Linux:** builds in CI; untested.
- **Windows:** builds in CI and plays games with `x2-player.exe`; one
  player's report so far (BlazBlue: Calamity Trigger,
  [#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)). The RetroArch
  core for this computer (`typex2_libretro.dll`) builds (up to 0.8.1 its export failed on
  Windows); not run in RetroArch by us yet, with OpenGL or (since the release after 0.9.1)
  Vulkan.
- **Android:** the app is built in CI with Tauri (`launcher/src-tauri/gen/android`); on the device it hides Export and Build tools, and the game page shows the pack instead of the build.

## Developing

```sh
cd launcher && npm install
npm run tauri dev       # uses the checkout's build/recompiler/x2recomp and build/x2-player
npm run dev             # the pages in a browser with mock data (#tools, #export, #game:kof13)
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> tools llvm
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> library "<game dir>"
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> scan "<folder>"
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> export android-retroarch "<game dir>"...
```

Before committing: `npm run check` (types, ESLint, locales) and `npm run build`;
`cargo clippy` in `src-tauri`. CI runs the front-end checks.

### Front end conventions

ESLint (`eslint.config.js`) enforces what it can:

- **One component per file** (`react/no-multi-comp`); shadcn's generated
  `src/components/ui` is exempt.
- **Imports go through the `@/` alias** (`src/`), never relative paths.
- **Every folder has an `index.ts`** exporting its contents. Code outside a
  folder imports the folder (`@/components/common`, `@/hooks`, `@/lib`); files
  inside it import their siblings by full path (`@/pages/game/ActionRow`).
- **A folder holds a feature and its parts:** `pages/<page>/` has the page and
  its rows and sections, `components/sidebar` the sidebar and its items,
  `components/games` the Build / Play button and the status badge.
- **State:** backend data through TanStack Query (`src/hooks`: `useAppState`,
  `useAction` for commands, `useEvents` for the backend's events); client state
  in Zustand stores (`src/stores`: the page shown, the job's progress and the
  logs); component state in `useState`.
- **All text comes from i18n** (`src/i18n/locales/*.json`, react-i18next).
  `en.json` is the reference and its keys are typed (`i18next.d.ts`), so a
  missing key is a type error; a missing translation falls back to English.
  `scripts/check-locales.mjs` checks every locale against it (keys, `{{values}}`
  and tags). Names the backend sends (layouts, export targets, tools) are
  translated by id in `src/lib/data/names.ts`; the backend's error messages are
  English.
- **UI components come from shadcn** (`npx shadcn@latest add <name>`, then
  export them from `src/components/ui/index.ts`).

Languages: English, Spanish, French, Portuguese (Brazil and Portugal), German,
Japanese, Korean and Simplified Chinese. The system's language is used unless
one is chosen in About; a new language is a file in `locales/` plus a line in
`LAUNCHER_LANGUAGES` (`src/i18n/i18n.ts`).
