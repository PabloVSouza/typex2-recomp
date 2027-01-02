# Changelog

Each release's section here becomes its GitHub release notes. The day-by-day
engineering history is in [docs/Progress-Log.md](docs/Progress-Log.md).

Versions follow [semantic versioning](https://semver.org); before 1.0 a minor
version may change how things work. Releases carry this project's code only:
games are recompiled on your computer from your own files.

## Unreleased

- **The window shows the game's name** ("Arcana Heart 3 LOVE MAX SIX STARS!!!!!! - Type X2 recomp")
  instead of only "Type X2 recomp": in its title bar, Mission Control and the task bar.

- **Movie sound no longer stops partway through** ([#30](https://github.com/PabloVSouza/typex2-recomp/issues/30),
  reported by alex2005jp): the music in BlazBlue Continuum Shift's intro stopped about halfway through
  the movie, and so did the sound in Persona 4 Arena's movies. Their audio comes in large WMA frames,
  and only part of each frame was played while the rest piled up. This also affected the movies in
  BlazBlue Calamity Trigger and Arcana Heart 3, and many of Samurai Shodown: Edge of Destiny's,
  among them the arcade cutscene after the second stage, whose dialogue cut out
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12), reported by jnanam).

- **Arcana Heart 3 loads faster:** the pause at the start of a fight went from about 3.6 s to
  2.6 s on the test tablet, and the other scene loads from 0.8-1.6 s to 0.2-0.65 s. The game's
  own decompressor now runs as native code, and the runtime keeps each folder's file list
  instead of reading it again for every file (games with large folders open files faster on
  Android). Rebuild the game in the launcher when it asks.

- **Samurai Shodown: Edge of Destiny no longer stops at startup now and then** ("guest trap at
  00485f30: divide by zero", about one start in four with OpenGL). A race between two of the
  game's own threads could make it take a blank settings record when `sv\CONFIG.BIN` is missing,
  with 0 coins per credit. The recompiler now fixes the order in which the game's file thread reads
  its requests. Rebuild the game in the launcher when it asks.

- **New game: Arcana Heart 3 LOVE MAX SIX STARS!!!!!!** (NESiCAxLive, version 1.51): playable on macOS
  and in the Android app, from the attract mode and opening movie through character and arcana select to
  fights with sound, and its test menu shows in Japanese; fights run at 60 fps on Android, in the app and in RetroArch. Sound
  needed more of XACT: version 3.5, music and voices streamed from their files, and xWMA
  audio. [Its page](https://x2recomp.pablosouza.dev/Game-Arcana-Heart-3).

- **Samurai Shodown: Edge of Destiny's intro shows with OpenGL and Vulkan:** the logos, the
  calligraphy and the opening movie were black (only "INSERT COIN" showed) because copying a
  movie frame into the screen failed in OpenGL, and in Vulkan kept an alpha value the game's
  draw then rejected ([#31](https://github.com/PabloVSouza/typex2-recomp/issues/31), thanks to
  [alex2005jp](https://github.com/alex2005jp)).

- **Update notices download the new version directly:** when a new release is out, the
  launcher's banner and its "What's new" window have a **Download** button that has the
  browser fetch this system's file (the macOS `.dmg`, the Windows installer or portable zip,
  the Linux AppImage or `.deb`, the Android APK), instead of only opening the release page.

- **Optional wider CPU affinity on big.LITTLE Linux/Android handhelds** (`X2_BIG_CORES=cluster`,
  off by default): guest, renderer and replay threads may use every core in the performance
  cluster instead of only the highest-clocked cores, so a prime core plus several performance
  cores no longer forces them all onto the prime core. Falls back to the previous selection when
  `cpu_capacity` is missing or uniform (thanks to [yazinnnn](https://github.com/yazinnnn),
  [#25](https://github.com/PabloVSouza/typex2-recomp/pull/25)).

- **Optional libretro frame pacer** (`X2_PACE_HZ=<hz>`, off by default): the core can keep
  `retro_run` at a fixed rate itself instead of relying on RetroArch's audio callback as the
  only frame limiter, avoiding audio-sync stalls on slow handhelds when `audio_sync` is off.
  A long frame resets the deadline instead of catching up, and RetroArch's fast-forward is not
  capped (thanks to [yazinnnn](https://github.com/yazinnnn),
  [#26](https://github.com/PabloVSouza/typex2-recomp/pull/26)).

- **Read-only asset cache in RAM** (`X2_FILECACHE_MB=<mb>`, off by default; 0 disables): small resource
  files read in full — in one read or a sequential run of reads — are served from memory on
  later opens, so repeated stage and character loads do not read the card again. Read-only files
  also get `POSIX_FADV_WILLNEED` readahead when opened on Linux and Android; a writable open,
  delete or move drops the cached copy, and hits check the file's size and mtime (thanks to
  [yazinnnn](https://github.com/yazinnnn), [#27](https://github.com/PabloVSouza/typex2-recomp/pull/27)).

- **Linux ARM GLES builds** (`-DX2_GLES=ON`): the libretro core can be built
  against GLES 3 headers without desktop OpenGL, with the GL entry points left
  for RetroArch's GLES library (for handhelds such as the RG35XX-H / H700; thanks to
  [yazinnnn](https://github.com/yazinnnn), [#28](https://github.com/PabloVSouza/typex2-recomp/pull/28)).

- **GL / GLES state caching and DrawPrimitiveUP batching:** the OpenGL and OpenGL ES
  renderers cache unchanged render/texture/VAO state and merge consecutive same-state
  `DrawPrimitiveUP` draws, cutting driver overhead on draw-heavy games such as KOF '98 UM FE.
  Output is unchanged; `X2_DRAWUP_BATCH=0` turns the merge off (thanks to
  [yazinnnn](https://github.com/yazinnnn), [#29](https://github.com/PabloVSouza/typex2-recomp/pull/29)).

## 0.10.7 - 2026-12-24

- **Sound no longer stutters in RetroArch when frames come late:** the core sends sound for the
  time that actually passed instead of a fixed amount per frame, so hit-stop, slow motion and
  short stalls no longer leave RetroArch short of sound (thanks to
  [yazinnnn](https://github.com/yazinnnn), [#24](https://github.com/PabloVSouza/typex2-recomp/pull/24)).

## 0.10.6 - 2026-12-23

- **Gouketsuji no longer crashes on Windows at the first fight:** the game leaves its tasks with
  setjmp / longjmp, and on 64-bit Windows the compiler's own version of these restored the wrong
  frame, so the game went on with corrupted registers and crashed. Windows builds now use the C
  runtime's setjmp / longjmp ([#23](https://github.com/PabloVSouza/typex2-recomp/issues/23), thanks
  to [alex2005jp](https://github.com/alex2005jp) for the crash logs).

## 0.10.5 - 2026-12-23

- **Crash reports on Windows name the game's code:** a crash in a recompiled game now says which
  of the game's functions it happened in and whether it read through a null pointer, with the
  game's registers and stack, so it can be traced whatever compiler built the game; the list of
  calls no longer stops after its first line
  ([#23](https://github.com/PabloVSouza/typex2-recomp/issues/23)).

## 0.10.4 - 2026-12-22

- **Clearer crash reports on Windows:** when the player crashes outside the game's own code (in a
  graphics driver, for example), the log now names the DLL and the offset inside it, with the
  chain of calls that led there, instead of a bare address. This helps track down crashes such as
  [#23](https://github.com/PabloVSouza/typex2-recomp/issues/23) (thanks to
  [alex2005jp](https://github.com/alex2005jp)).

## 0.10.3 - 2026-12-21

- **A portable Windows download** (`x64-portable.zip`): unzip and run, with the settings and
  builds kept in `data\` beside the app; no installer, nothing in the registry or in Add or
  remove programs ([#21](https://github.com/PabloVSouza/typex2-recomp/issues/21), thanks to
  [alex2005jp](https://github.com/alex2005jp)).
- **KOF 2002 UM's buttons follow the game's own setting:** pads, keys and the touch pad sent
  A B C D to the wrong cabinet buttons unless the test menu's INPUT SETTING was changed to
  "A B C D"; they now match its factory setting, "A D B E", as in the other KOF games. If you
  changed it, pick DEFAULT there again
  ([#22](https://github.com/PabloVSouza/typex2-recomp/issues/22), thanks to
  [ojenarjayson1126](https://github.com/ojenarjayson1126)).
- **Test menu settings stay saved in KOF 2002 UM, KOF '98 UM and KOF '98 UM FE:** the games
  look for their saved settings after moving to drive D:, a move the player ignored, so each
  start went back to the defaults (language, blood, buttons, ...). The current directory now
  works as on Windows. When you save, pick YES in the confirmation that follows SAVE&EXIT: NO is
  selected at first ([#22](https://github.com/PabloVSouza/typex2-recomp/issues/22)).

## 0.10.2 - 2026-12-20

- **Discord shows what you play** (desktop): with the Discord app running, your profile shows
  "Playing Type X2 Recomp", the game and how long you have played it. Settings → General →
  Show the game on Discord turns it off (`X2_DISCORD=0`).
- **Full screen should no longer flicker on older AMD cards** (Windows, OpenGL): with the full screen
  mode on Desktop, the player now takes the screen exclusively at the desktop's resolution
  instead of covering it with a borderless window, which flickered on a cabinet with a Radeon
  HD 7800 and a CRT ([#19](https://github.com/PabloVSouza/typex2-recomp/issues/19)).
  `X2_EXCLUSIVE=0` brings back the borderless window.

## 0.10.1 - 2026-12-19

- **Vsync that stalls is no longer retried every 10 seconds** (OpenGL): when a swap stalls
  again right after the player turns vsync back on, vsync stays off for the rest of the session.
  Each switch could flash a full screen window; this is the likely cause of the flicker on a
  Windows cabinet with a CRT and an older Radeon card
  ([#19](https://github.com/PabloVSouza/typex2-recomp/issues/19)).

## 0.10.0 - 2026-12-19

- **Fixes from [neneHC](https://github.com/neneHC)'s fork, with thanks:**
  - KOF XII's characters were missing on Linux: the shader translator relied on an order of
    evaluation C doesn't guarantee, which GCC builds got wrong.
  - Compressed (DXT) textures that a game loads at another size or with a colour key were left
    empty ("cannot convert texture" in the log); SSF4 loads some this way. They are now decoded,
    scaled and compressed again.
  - The RetroArch core builds on Linux again, and the launcher's game page no longer comes up
    blank on Linux (WebKitGTK).

  Everyone who has contributed is now listed in [CONTRIBUTORS.md](CONTRIBUTORS.md).

- **Cabinets and arcade encoders without a fork.** Coin (`k`) and Start (`s`) can now go on any
  button in `X2_PAD`, as can Test and Service, and Back, Start, the Share button and the paddles
  can be mapped like the other buttons. A controller SDL has no layout for (many arcade
  encoders) is no longer ignored: it opens as a plain joystick with its buttons numbered `b0`,
  `b1`, ..., which the launcher's *Assign* reads too. See
  [Cabinets and arcade encoders](https://x2recomp.pablosouza.dev/Controls#cabinets-and-arcade-encoders).

- **The recompiler is Rust.** `x2recomp` and the archive tools (`arc`, `kofarc`, and the
  lifter test) moved from C++ to Rust; the C they generate is byte for byte what the C++
  version wrote, for every game. Capstone is now built into `x2recomp` (5.0.6, from its Rust
  crate), so the launcher's kit carries no Capstone library, and building from source needs
  Rust ([rustup](https://rustup.rs)) instead of a Capstone package.

- **No more C++ in the build.** The Vulkan renderer compiles its shaders to SPIR-V with a small
  compiler of its own (`gfx/glsl_spv.c`) instead of glslang, so building needs only a C compiler
  and Rust, and the Android packs and RetroArch core no longer carry the C++ library. Shaders
  compiled once are cached in a new file: the first run of each game after updating compiles
  them again.

  **This is new code in every game's Vulkan renderer** (Android, Linux, Windows and the
  RetroArch core; Metal on macOS doesn't use it). It was checked against glslang on every
  shader of the 14 games, but if a game looks wrong, freezes, or logs "shader failed to
  compile" on Vulkan, please report it, with the game and your device, in
  [GitHub issues](https://github.com/PabloVSouza/typex2-recomp/issues) or on
  [Discord](https://discord.gg/bEQYMsEe9A); every report helps, even "it works". Meanwhile,
  the OpenGL renderer (`X2_RENDERER=gl`, or the core's Renderer option) avoids the new code.

- **Documentation in nine languages** at https://x2recomp.pablosouza.dev/: English plus Spanish,
  French, Portuguese (Brazil and Portugal), German, Japanese, Korean and Simplified Chinese. Each
  translated page shows the date of the English version it follows and links to the English page,
  which is always the most accurate and current.

- **Full screen at start works on CRTs and changed display modes.** A game set to start in
  full screen could flicker and show the picture too large until F11 was pressed twice, with
  the desktop's display mode or one of its own (a CRT at 640×480, for example); it now goes
  full screen the way F11 does
  ([#19](https://github.com/PabloVSouza/typex2-recomp/issues/19)). On a desktop smaller than
  1280×720 the window also fits the screen.

## 0.9.7 - 2026-12-17

- **Controllers start with the console layouts.** Each game's default controller layout is now
  the one its PS3 / Xbox 360 version uses, in the app, the player and the RetroArch core:
  - Every KOF: light punch (A) on Square / X, heavy punch (C) on Triangle / Y, light kick (B) on
    Cross / A, heavy kick (D) on Circle / B, as before; the shoulders now as KOF XII / XIII on
    consoles: L1 both punches (A+C), L2 both kicks (B+D), R1 evade (A+B), R2 blowback (C+D).
    Gouketsuji Ichizoku Matsuri follows them.
  - BlazBlue CS / CT, Chaos Breaker, Samurai Shodown EoD: A Square, B Triangle, C Circle, D
    Cross (BlazBlue CS on PS3); the throw (B+C) moves from Circle to R1.
  - Persona 4 Arena: A (light attack) Square, B (heavy attack) Cross, C (light Persona) Triangle,
    D (heavy Persona) Circle.
  - Super Street Fighter IV already had its console layout.

  The keyboard's default keys follow: the pad's L1 / R1 and L2 / R2 are the ends of its two rows.
  Games or players with a layout of their own keep it. A + C and B + D are new choices in the
  layout editor and for touch buttons.

## 0.9.6 - 2026-12-17

- **Set up your controls once, in Settings → Controllers.** Pick each player's controller (any
  connected one, by name, or the keyboard) and its button names (Xbox or PlayStation, detected
  from the controller or chosen by hand). Pick the layout: a controller, or an arcade stick
  (4 in a row, 3 + 3, 4 + 4, or 4 + 4 with LB / LT first), which puts each game's buttons on the
  stick's rows as on the cabinet (KOF's A C over B D, Street Fighter's punches over kicks,
  BlazBlue's A B C over D). Then fine-tune single buttons per kind of game (KOF and others,
  Street Fighter IV, BlazBlue and others) on the picture of your controller or stick.
- **Every game follows these settings.** A game's page shows what it gets, and *Customize for
  this game* gives it controls of its own, starting from these. Games set up before keep their
  layout, as customized.
- **Player 2 can have a layout of their own**, for the second controller or the keyboard's
  player 2 keys (the same as player 1 unless you change it).
- **The keyboard is drawn with both players' keys** in their colours, so a shared keyboard shows
  at a glance which keys are taken, and a key both players use stands out.
- **A Settings page.** The launcher's settings in one place, in tabs: General (language,
  updates, data folder, command line), Controllers and, on computers, Build. About now only says
  what the launcher is.
- **The controller picture fits phones and tablets.** On a narrow screen (a phone, a tablet held
  upright) its labels were too small to read; it now shows the controller alone, larger, with a
  list of its buttons and what each does under it.
- **For the command line:** `X2_PAD2` (player 2's layout), `X2_PLAYER1` / `X2_PLAYER2` (each
  player's controller by name, or `keyboard`) and `x2-player --list-pads`; see
  [Debugging](docs/Debugging.md#switches).

## 0.9.5 - 2026-12-17

- **Set up your controller on a picture of it.** The launcher's game page now draws a controller
  with what each button does in that game (A, A + B, throw, ...), and lights up the buttons you
  hold. Click a button on it to choose what it presses. Button names follow your controller:
  Xbox (A B X Y, LB RB LT RT) or PlayStation (✕ ○ □ △, L1 R1 L2 R2), detected once you press a
  button on it, or chosen by hand. The list of actions with Assign stays below the picture.
- **KOF's spare buttons E and F can go on the pad.** The cabinet panel has six buttons and KOF
  uses four; `e` and `f` in `X2_PAD`, and E and F in the launcher's controls screen, send the
  other two, so a 6-button layout no longer needs a modified build. The default layout is
  unchanged ([Controls](docs/Controls.md#x2_pad) has an example with E on L1 and F on R1).
- **The launcher's controls screen fits Chaos Breaker and Persona 4 Arena.** It treated them as
  KOF games: it showed KOF's buttons, and a layout saved there sent C to the wrong cabinet
  button. They now get the BlazBlue panel they play on (A B C D), as the games themselves do.
  If you saved a layout for either game in the launcher, reset it on its game page.

## 0.9.4 - 2026-12-14

- **Chaos Breaker has its music.** The game plays its background music as MIDI files through
  DirectMusic, which was missing, so only the sound effects played
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)). The music now plays with
  GeneralUser GS, a free General MIDI SoundFont built into the game (its build downloads 32 MB
  once). The instruments sound close to the cabinet's but not identical.
- **Ways to support the project, if you want to.** typex2-recomp is free and stays free;
  the launcher's About page and the README now link to GitHub Sponsors, Buy Me a Coffee
  and lava.top for anyone who would like to help.

## 0.9.3 - 2026-12-13

- **The launcher no longer reacts to the controller while you play.** It kept reading the
  controller in the background, so playing a game moved through its menus and could start
  builds or other games ([#18](https://github.com/PabloVSouza/typex2-recomp/issues/18)). It now
  ignores controllers while a game runs and whenever its window is not the focused one.

## 0.9.2 - 2026-12-11

- **Choose where the launcher keeps its data.** About → Data folder → **Change…** moves the
  settings, game builds and downloaded tools to a folder of your choice (another drive, next
  to your games), and `x2-player` follows it. After reinstalling the OS, choosing that folder
  again picks everything up as it was. For a fully portable setup on Windows, a
  `portable.txt` file next to `Type X Recomp.exe` keeps everything in a `data` folder beside
  it (next to the AppImage on Linux)
  ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15)).
- **The RetroArch core uses Vulkan on Linux and Windows**, as it already did on Android:
  with RetroArch's `vulkan` video driver the core draws with the same Vulkan renderer as the
  standalone player, and with OpenGL otherwise (the core option Renderer picks OpenGL). The
  core links no Vulkan library, so it still loads on computers without a Vulkan driver. Not
  yet tried in RetroArch on those systems: reports welcome.

## 0.9.1 - 2026-12-11

- **Start games without the launcher, for arcade cabinets and front ends.** Once a game is
  built, `x2-player "<game folder>"` starts it with the settings made in the launcher: the
  player finds the game's library and settings in the launcher's folder by itself
  ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15)). About → **Add to PATH**
  makes `x2-player` a command on macOS, Linux (AppImage included) and Windows; the same
  button removes it.
- **KOF Maximum Impact Regulation A no longer drops hit sounds.** The game plays each sound
  again with a plain Play, and a sound that had played to its end stayed at its end, so more
  than half the hits in a fight were silent
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)). As in DirectSound, a sound
  that played to its end now starts over the next time.

## 0.9.0 - 2026-12-07

- **Resolution, aspect ratio and display mode settings for every game.** In the launcher, under
  Display ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15)):
  - **Resolution**, for the games that have an SD mode (640×480) besides HD: SSF4 AE, both
    BlazBlue, Samurai Shodown EoD, KOF XII and Persona 4 Arena. SSF4 AE, BlazBlue CT and
    Samurai Shodown lay out a real 4:3 picture in it; the others draw their widescreen picture
    between bars, and only that picture is shown. Also a RetroArch core option.
  - **Aspect ratio**: the game's own, stretched to fill the screen, 4:3 or 16:9.
  - **Full-screen display mode**: the display switches to that mode in full screen (640×480,
    800×600, ... for a CRT) instead of keeping the desktop's.
- **Two players on one keyboard, with the keys you choose.** Each player's keys work as a
  controller, so they follow the game's pad layout and every game gets all its buttons:
  player 1 moves with W A S D and plays on U I O P / J K L ;, player 2 with the arrows and
  the numpad; start 1 / 2, coin 5 / 6. The launcher's game page has a Keyboard tab to
  change them. This replaces the old keys (arrows and Z X C V for player 1 only).

## 0.8.6 - 2026-12-07

- **Games no longer freeze when started from the launcher after printing Japanese text.** The
  launcher stopped reading a game's output at the first line that wasn't UTF-8 (KOF '98 UM
  prints Shift-JIS at member select); the game then froze the next time it wrote, for instance
  at SAVE&EXIT in its test menu
  ([#14](https://github.com/PabloVSouza/typex2-recomp/issues/14)). The output is now read
  whatever its encoding.

## 0.8.5 - 2026-12-06

- **Persona 4 Arena no longer crashes at the start of some stages.** The TV studio stage
  (and any other that uses one) loads a volume (3D) texture, which the runtime did not
  support: the load failed and the game crashed when it used the texture
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)). Volume textures now work
  in all three renderers.
- **Gouketsuji's music no longer turns into noise.** The game streams its music and voices
  into sound buffers whose size isn't a whole number of samples; after each pass through the
  buffer the samples started on a different byte than the runtime read them from, which
  played as a loud hiss ([#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)).
- **The launcher shows NESiCAxLive games as NESiCAxLive** (Persona 4 Arena, Gouketsuji,
  KOF 2002 UM, KOF '98 UM FE) instead of Type X2, the hardware they run on.

## 0.8.4 - 2026-12-04

- **A lock deleted while held no longer comes back locked.** A Windows critical section the
  game deleted while a thread still held it had its lock reused, still locked, by the next one
  created, so the first thread to wait on that one waited forever.
- **Logs for stuck games:** with `X2_BT`, each thread's backtrace now lists the locks it holds
  and the one it waits for, with that lock's owner. Investigating a hang of Super Street
  Fighter IV AE at "Initializing..." on Linux
  ([#11](https://github.com/PabloVSouza/typex2-recomp/issues/11)).

## 0.8.3 - 2026-12-04

- **Linux: games start on Debian 13 and other distributions without Ubuntu's libraries.**
  The launcher brings FFmpeg and the other libraries x2-player needs, but those libraries
  looked for their own dependencies (such as `libssh-gcrypt-4`, which Debian 13 dropped) on
  the system instead of next to them
  ([#10](https://github.com/PabloVSouza/typex2-recomp/issues/10)).

## 0.8.2 - 2026-12-03

- **The RetroArch core can be exported on Windows.** Export → *RetroArch core for this
  computer* failed on Windows: CMake was not given the downloaded clang, the build needed a
  zlib and a Vulkan SDK the computer doesn't have, and the core's RetroArch side had only
  been written for macOS, Linux and Android. The export now builds `typex2_libretro.dll`
  with the launcher's own tools (zlib is built from source, the desktop core needs no
  Vulkan). Not tested in RetroArch on Windows yet: reports welcome.

## 0.8.1 - 2026-12-03

- **Text on Windows; Persona 4 Arena no longer closes after Start there.** On Windows the
  runtime found no system font at all, so games drew no text, and Persona 4 Arena quit when
  it asked for a glyph after Start. It now uses Windows' own fonts (Yu Gothic, Meiryo or MS
  Gothic for Japanese, Arial or Segoe UI for the rest).

## 0.8.0 - 2026-12-01

- **New game: The King of Fighters '98 Ultimate Match Final Edition** (NESiCAxLive):
  attract mode, the test menu, team select and fights on macOS, and fights at 60 fps in the
  Android app. Not played by hand yet.
- **New game: Chaos Breaker** (Type X, 2004): attract mode, the test menu, character
  select and fights on macOS, and fights at 60 fps in the Android app. Pads get BlazBlue's
  button layout (A B C D in a row). Not played by hand yet.
- **New game: Persona 4 The Ultimate in Mayonaka Arena** (NESiCAxLive): attract mode,
  character select and fights with sound on macOS, fights at 60 fps in the Android app. Its
  data is encrypted with a key that belongs to the cabinet, not to the game files: when you
  build it, the launcher downloads the key from OpenParrot's public source into the game's
  `TypeXmulti` folder (copy that folder along to Android). Not played by hand yet.
- **XACT sound:** games using Microsoft's XACT 3 audio engine now have sound (Persona 4
  Arena is the first).
- **RetroArch:** KOF '98 UM Final Edition gets the KOF 8-button stick preset like the
  other KOF games.
- **KOF 2002 UM no longer crashes in attract mode.** After about two and a half minutes
  of attract mode the game stopped: its logo screens are BMP files, which weren't
  loaded. BMP images now load.

## 0.7.6 - 2026-11-28

- **Android exports without git.** Exporting game packs or the RetroArch core failed with
  "Configuring failed ... FetchContent" on computers without git (most Windows PCs): two
  libraries the build downloads (glslang, SDL) were fetched with git. They now come as
  release archives, checked against their SHA-256.

## 0.7.5 - 2026-11-28

- **adb downloads again on Windows and macOS.** Google replaced the Android platform tools
  37.0.3 downloads with rebuilt files under the same names, so Settings → Tools refused them
  ("its checksum differs"). The launcher now expects the new files, and if Google replaces
  a file again, it checks the download against the checksum Google publishes for it instead
  of refusing it.

## 0.7.4 - 2026-11-27

- **Windows: building with an installed LLVM.** With LLVM's own clang on `PATH` and no
  downloaded clang, building a game failed with "unsupported option '-fPIC' for target
  'x86_64-pc-windows-msvc'" ([#8](https://github.com/PabloVSouza/typex2-recomp/issues/8)).
  That clang builds for MSVC and can't build games; the launcher now says to download LLVM
  clang in Settings → Tools instead.
- **Slow frames in the log (Vulkan).** `X2_PACELOG=<ms>` under a game's Environment logs
  frames that take longer than that (at most one line a second), with how long each waited
  for the GPU and where the rest went. It helps find slowdowns such as the one reported on
  BlazBlue: Calamity Trigger's Litchi stage.

## 0.7.3 - 2026-11-27

- **BlazBlue: Calamity Trigger: Bang's stage drawn in full.** The temple, the posts and
  chains in the foreground and the gears were black shapes
  ([#7](https://github.com/PabloVSouza/typex2-recomp/issues/7)). A texture slot the game
  leaves empty now reads as transparent black instead of opaque black, in all three
  renderers.

## 0.7.2 - 2026-11-26

- **8-button stick layouts match RetroArch's.** The launcher's and the Android app's
  8-button layouts, and the core's *8-button stick* option, now put the same combinations
  on the same buttons as a RetroArch setup with the Game default layout: KOF X / R1 / A are
  C+D / B+C+D / A+B, BlazBlue and Samurai Shodown R1 / A are A+B+C / A+B, and Gouketsuji
  gets the KOF arrangement with punches over kicks. SSF4: L1 / L2 press all three punches /
  kicks, the punches and kicks on the rest of each row (the default layout). Games set to
  the 8-button layout before need it picked again in their settings.
- **Android app: a game's `x2.env` is its settings.** The app now reads each game's `x2.env`
  again whenever it starts, so a change made there (by hand, or by another tool) shows in the
  app and is no longer overwritten the next time the game's settings are saved.

## 0.7.1 - 2026-11-26

- **KOF 2002 UM no longer hangs at boot** at "サーバー認証を行います" (server
  authentication), which happened about one boot in eight. New threads now get their
  thread id before they start running, as on Windows.
- **Gouketsuji runs at 60 fps in RetroArch** (about 46 in fights before).
- **RetroArch core: more headroom for every game with Vulkan.** The game's frames are now
  prepared on a thread of their own, as in the Android app, while RetroArch waits for the
  display and the audio, instead of after those waits.
- **Gouketsuji renders at 1x** by default: it builds its sprites at its own resolution, so 2x
  only cost GPU time. The render scale setting still changes it.

## 0.7.0 - 2026-11-26

- **New game: Gouketsuji Ichizoku Matsuri Senzo Kuyou** (Type X2, NESiCAxLive). Attract mode
  with its opening movie, coin / start, character select, fights with sound and the test menu
  on macOS; scripted fights at 60 fps in the Android app. Not played by hand yet:
  [page](docs/Game-Gouketsuji-Matsuri.md).
- **New game: The King of Fighters 2002 Unlimited Match** (Type X2, NESiCAxLive). Attract mode,
  coin / start, team select and fights with sound on macOS; scripted fights at 60 fps in the
  Android app and in RetroArch. Not played by hand yet: [page](docs/Game-KOF-2002-UM.md). NESiCAxLive games that
  need the NESiCAxLive service get an offline stand-in for it, and the NESiCA card reader
  reports no card.
- **Vulkan (Android, Windows, Linux):** two writes in a row to the same image (a game's
  `StretchRect` into the same target, texture uploads) now wait for each other. Khronos'
  validation layer reported them in BlazBlue: Calamity Trigger; a desktop driver may run them
  out of order. A possible cause of the box of missing effects on Windows with NVIDIA
  ([#7](https://github.com/PabloVSouza/typex2-recomp/issues/7)).
- **Movies:** games that wait for a movie with `WaitForCompletion` now wait for its end (it
  reported the end at once), and a sample grabber hands out the format and size the game asked
  for.
- **Android and Linux:** game files are found whatever the case of their names, as on Windows.
- **KOF on touch screens:** the on-screen buttons put punches over kicks, as for SSF4: A C (light
  and heavy punch) on the top row, B D (light and heavy kick) below. Pads and the stick preset
  already did. In KOF 2002 UM the keyboard's Z X C V now press its A B C D.
- **Touch buttons (Android app):** a game's settings choose the on-screen buttons: this
  project's layout (the default), Neo Geo (A B C D in a row; not for SSF4) or a custom one,
  two rows of four where each button presses a game button or a combination
  (`X2_TOUCH_BUTTONS`). The buttons sit closer to the screen's edge, and COIN / START at the
  bottom in the middle (at the top when the buttons leave no room).
- **RetroArch core: every setting of the app, per game.** *Quick Menu → Core Options* has the
  renderer, render scale, FPS counter, button layout, on-screen touch pad, touch buttons
  (including a custom pad) and log detail. Each game keeps its own settings, saved as they
  change, with no "Save Game Options" needed. The core no longer reads the app's settings from
  `x2.env`. Needs RetroArch 1.15 or later for per-game settings.
- **RetroArch core: the touch pad and the FPS counter**, the same as in the app, out to the
  screen's edges with Vulkan or OpenGL. Turn RetroArch's own overlay off to use the touch pad.
- **OpenGL ES (Android devices without Vulkan 1.3, or the OpenGL renderer chosen):** 16-bit
  textures with alpha (A1R5G5B5, A4R4G4B4) are converted for OpenGL ES, which can't take them
  as they are. KOF '98 UM's palettized sprites (title logo, fights) were black.
- **Android app:** a game whose folder was found before the app supported it (listed as not
  supported yet) no longer stays in the library as a second card without Play once a newer app
  supports it.
- **Japanese text from the NESiCAxLive games:** KOF 2002 UM and Gouketsuji see code page 932
  (Shift-JIS), as on the cabinets' Japanese Windows. KOF 2002 UM's boot screen was garbled.
- **Android:** text a game asks for in a black (900) weight is drawn heavier, closer to the
  Mac: Gouketsuji's menus looked light in the device's single-weight CJK font.
- `X2_VK_VALIDATE=1` turns on Khronos' validation layer and puts its messages in the log
  (for reports from Windows and Linux; needs the Vulkan SDK).
- **Windows:** the game window and `x2-player.exe` show the launcher's icon,
  not a blank one.

## 0.6.5 - 2026-11-23

- **BlazBlue: Calamity Trigger** no longer crashes after a few fights
  ("vm_alloc ... heap-large failed", then a host fault,
  [#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)). A released
  texture kept its pixels in the game's memory, and Calamity Trigger, which
  loads each fight's textures anew, used up its 2 GB. Every game frees them
  now.

## 0.6.4 - 2026-11-21

- **Launcher on Windows:** compiling a game no longer fails with
  `'x2/recomp.h' file not found`. The launcher handed the compiler its own
  folder in a form (`\\?\C:\...`) where Windows doesn't read `/` as a folder
  separator.

## 0.6.3 - 2026-11-20

- **Android app:** "Allow access" opens Android's "All files access" page again
  (it failed with "Java exception was thrown" on every device,
  [#4](https://github.com/PabloVSouza/typex2-recomp/issues/4)); where a device
  lacks that page, it opens the list of apps with that access, or the app's info page.

## 0.6.2 - 2026-11-19

- **Vulkan (Android):** SSF4's small text (CREDIT(S), INSERT COIN(S)) no longer shows
  stray marks around the letters: a texture filled a piece at a time starts out
  zeroed, as with OpenGL and Metal, not holding what a freed texture left.
- **RetroArch:** `X2_PADLOG` logs directions too.

## 0.6.1 - 2026-11-19

- **RetroArch on Android:** two buttons pressed together (SSF4's Focus Attack,
  throws) need RetroArch's Input Block Timeout at 2 ms; the docs and known
  issues say how.

- **Launcher on Android:** the controller layout's Assign reads every button
  of controllers Android doesn't know, such as arcade sticks, including L2 and
  R2 when they are triggers. Before, those buttons couldn't be assigned, and
  sometimes no button registered at all.

## 0.6.0 - 2026-11-19

A launcher you can use from the couch: game art, controller navigation and a
full-screen mode.

- **Launcher:** game art on the library cards and the game page (the
  user's own ES-DE media, else the console port's image from libretro's
  thumbnail server, fetched once); the board, year, publisher and status as
  icons; on narrow screens (a tablet held upright) the sidebar becomes an
  icon rail and the content gets the width. Refresh reloads the art.
- **Launcher:** controller navigation: the d-pad or stick moves between
  controls, A plays the focused game, X opens its page, B goes back. While
  a controller is in use the focused control stands out (the others fade)
  and stays in the middle of the page as it scrolls.
- **Launcher:** full-screen mode: the button by the logo slides the menu
  away and the library takes the width. A controller switches to it; left
  from the page's edge or Y shows the menu over the page, and going back to
  the page hides it.
- **Launcher on Android:** runs at the display's fastest refresh rate
  (90 Hz on the test tablet); the games keep 60.

## 0.5.0 - 2026-11-19

Samurai Shodown: Edge of Destiny at 60 fps on Android, OpenGL as a full
fallback renderer, and a better layout on upright screens.

- **Samurai Shodown: Edge of Destiny** on Android runs in the game's own SD
  mode (640×480, 4:3) by default: fights at 60 fps on the test tablet,
  where HD showed 35-40. `X2_HD=1` in the game's `x2.env` chooses HD, and
  `X2_HD=0` SD on a computer.
- **Samurai Shodown: Edge of Destiny:** the floors are lit all over, not
  only in a square around the fighters, with no dark shape moving over the
  background. The game's own frame limiter is
  off (the runtime paces it), so it no longer costs RetroArch frames.
- **OpenGL / OpenGL ES** stays as the renderer for devices without Vulkan
  1.3, with the same features as Vulkan and Metal: shadow maps (Samurai
  Shodown: Edge of Destiny) now render on it too, and RetroArch's Restart
  works with it as with Vulkan.
- **`X2_SCENE_SCALE`** (opt-in, all renderers): draws a game's 3D scene and
  its effects at a fraction of their size, the HUD at full size. Samurai
  Shodown: Edge of Destiny in HD holds 60 fps on the test tablet at `0.75`.
- **Android, held upright:** the picture sits at the top and the touch
  stick and buttons get the space below it, side by side, instead of
  overlapping each other and the picture.
- **Android (Vulkan):** the picture is drawn in one pass. A block of
  coloured garbage beside 4:3 pictures (on Mali GPUs) is gone, and so,
  very likely, are the single black frames that made movies blink.

## 0.4.0 - 2026-11-18

Samurai Shodown: Edge of Destiny starts working, and clearer build errors.

- **Samurai Shodown: Edge of Destiny** (in progress): recompiles and runs
  in its HD mode, from attract mode to fights, with its stages, toon-shaded
  fighters and their shadows, on macOS and Android. It is in the launcher and
  the Android app, with BlazBlue's pad layout (R in place of D). See its
  [page](docs/Game-Samurai-Shodown-EoD.md).
- **Launcher:** when recompiling fails, the notification shows the
  compiler's last lines and its exit code, not only "Compiling ... failed:"
  (the full output is in Log).

## 0.3.1 - 2026-11-17

Faster on Android, and Load State fixed in RetroArch.

- **Android:** games run faster. Game code is now built with link-time
  optimisation, and calls between its parts are cheaper. **The King of
  Fighters XIII Climax** holds 60 fps in fights on every stage tested on
  the test tablet; before, most stages ran at about 50.
- **Save states in RetroArch:** Load State works with RetroArch's "Undo Load
  State" backup (on by default), which the core used to refuse silently.
  After a game's movie, saving and loading no longer pause the game for a
  second.

## 0.3.0 - 2026-11-16

Save states, and KOF XIII in English.

- **Save states**, in the standalone app (F5 saves, F7 loads) and in
  RetroArch. A state loads on the screen it was saved on, such as the same
  fight, until the game is closed. States hold the game's whole memory, so
  they are large (55-550 MB); see [Save states](docs/Save-States.md).
- **The King of Fighters XIII** starts in English. A language you saved in
  the test menu still applies.

## 0.2.1 - 2026-11-16

The license, and two fixes for the Android app.

- **License:** the project is now GPL-3.0-or-later. The libraries the builds
  include are listed with their licenses in THIRD-PARTY.md.
- **Android app:** game packs now go to `TypeX2/packs` on the device's
  internal storage, where Send to device and file managers can both put
  them (Android hides `Android/data` from file managers). Packs sent before
  the app had ever been opened were not installed.
- **Android app:** the update check works (it failed silently there).

## 0.2.0 - 2026-11-16

The launcher becomes the Android app, and games' code travels as packs.

**Updating the Android app: uninstall the old one first.** The new Type X2
app is signed with the project's release key, so Android refuses to install
it over an older Type X2 app. Your saves and settings are in your game
folders and stay.

1. On the device, uninstall **Type X2**: long-press its icon → App info →
   Uninstall (or Settings → Apps → Type X2 → Uninstall).
2. Install `typex2-android.apk` from this release and open it. Allow "All
   files access" when it asks: it reads your ROMs folder and writes each
   game's `x2.env`.
3. In the launcher on your computer, Export → **Game packs for the Android
   app** with your games, then **Send to device** (USB debugging on). Or
   copy the `x2-*.so` files to `Android/data/com.typex2.recomp/files/packs`
   on the device.
4. Open the app again: it installs the packs and lists your games. ES-DE
   launches them as before.

Later versions of the app update in place.

- **Android app:** the Type X2 app is now the launcher itself, with its
  library, game pages and settings, and comes from the releases page. It
  carries no game code: export **game packs** in the launcher on your
  computer and send them to the device. A new pack (after a runtime fix, or
  another game) needs no new app. The app finds your games in ES-DE's ROMs
  folder, writes each game's settings to its `x2.env` (ES-DE launches use
  them), and runs full screen.
- **Launcher:** games not supported yet are listed too, under their
  folder's name, as *Not supported yet*. The "Also supported" list is gone.
- **Launcher:** sends an Android export straight to a connected device: the
  game packs to the app, or the RetroArch core to RetroArch's downloads, ready
  for *Install or Restore a Core*. Android's platform tools (`adb`) download
  from Build tools when needed.
- **Launcher:** Log → Report a problem copies a report (version, system,
  games, logs; your home folder hidden) and opens a new GitHub issue for it.
  The Log page no longer goes blank in newer web engines.
- **RetroArch:** a closed game now leaves 1-3 MB behind (was 4-20).
- **Android (Vulkan):** BlazBlue Calamity Trigger no longer stalls briefly at
  character select while textures upload.

## 0.1.1 - 2026-11-16

Smoother games, RetroArch Reset, and a launcher that tells you about updates.

**Frame pacing:** steadier in every game. The games' own frame
timers no longer fight the runtime's, and their worker threads no longer
wake each other for nothing. BlazBlue's late frames dropped by half or more.

**Android:**

- RetroArch: Reset restarts the game.
- BlazBlue Calamity Trigger: a shorter pause at fight start.
- KOF XII: bold text is bold again.
- Requires Vulkan 1.3 (most devices from 2022 on, with Android 13 or later).
  OpenGL ES is no longer a supported fallback.

**macOS:** KOF XII's left credit counter shows "00" again.

**Launcher:** tells you when a new version is out, with the release notes
and a link to the downloads (About → Updates turns it off).

## 0.1.0 - 2026-11-15

The first release.

**Games** (Taito Type X / Type X2):

- The King of Fighters XII, XIII and XIII Climax
- Super Street Fighter IV Arcade Edition
- BlazBlue: Calamity Trigger and Continuum Shift
- The King of Fighters '98 Ultimate Match
- The King of Fighters: Maximum Impact Regulation A

**Platforms:**

- macOS (Apple Silicon): play in the launcher, rendered with Metal.
- Android: a RetroArch core with your games (switch games without
  restarting RetroArch), or a standalone app ES-DE can launch. Vulkan, with
  OpenGL ES as a fallback.
- Linux and Windows: the launcher builds the Android exports; playing there
  is untested, so reports are welcome.

**Launcher:** add your game folders (or scan a folder of them), recompile
them on your computer, play, or export for Android. Build tools download on
demand. In 9 languages.

**Controls:** gamepads and arcade sticks with per-game layouts, remapped by
pressing the buttons; touch controls on Android.
