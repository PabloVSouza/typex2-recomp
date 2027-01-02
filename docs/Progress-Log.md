# Progress log

Milestones, newest first. `git log` has the details.

## 2026-12-30: Arcana Heart 3 LOVE MAX SIX STARS!!!!!!; XACT 3.5, xWMA

- **Arcana Heart 3 LMSS** (NESiCAxLive 1.51, `games/ah3`): a 74 MB executable, 9249 functions found (98.1% of the code). It uses Gouketsuji's iDmac I/O board and the emulated nesys client, and runs offline. It renders on a thread of its own, which composites a layer texture and presents it.
- **XACT 3.5** (`hle/xact.c`): its class ID; **streaming wave banks** (`CreateStreamingWaveBank`: the bank's header and entries are read, and each wave is `pread` from the file the first time it plays, so the 222 MB voice bank is not loaded); sound banks listing any number of wave banks (the main one lists 55, the old table held 16 names); **xWMA** waves, decoded by FFmpeg's WMA 2 decoder fed one block at a time (`x2_xwma_decode` in `video_ffmpeg.c`; the block size and byte rate come from XACT's tables, indexed by the wave's align byte). A track takes 5-55 ms to decode on the M3 when it starts.
- **Its test menu** relies on two Direct3D 9 rules. A `Clear` asking for depth or stencil with no depth surface bound fails and clears nothing: the render thread clears that way every frame, over the menu text the main thread draws into the back buffer. A fixed-function stage reading `D3DTA_TEXTURE` with no texture bound acts as `SELECTARG1(CURRENT)`, as in Wine: the menu's black backgrounds and white frames are drawn untextured through the font's texture × diffuse stage, and sampled an empty texture as transparent. `ffp_ps` now rewrites such stages before building the shader, which covers all three renderers.
- **Pre-transformed vertices are no longer depth-clipped:** AH3 draws its fighters as XYZRHW quads at z = 30000 with the depth test off, and every renderer dropped them past the far plane (the fights showed the stage and the HUD only). D3D9 does not clip pre-transformed vertices, as Wine notes too; the FFP vertex shader (`ffp.c`) now saturates their z before scaling by w, so all three renderers keep them.
- Buttons from INPUT CHECK: A B C D on SHOT1-4 and E on SHOT6 (A B C over D - E); the BlazBlue group's pads, with E on R1.
- **Android app:** fights run at 60 fps on the test tablet (Vulkan), about 6 ms of game work a frame in a fight; scene loads pause 0.8-3.9 s (about 1 s on macOS).
- **Samurai Shodown's intro with OpenGL and Vulkan** ([#31](https://github.com/PabloVSouza/typex2-recomp/issues/31)): the game copies each movie frame and logo from a plain texture with `StretchRect`. GL only blitted between framebuffers, so it now draws the texture as a sampled triangle, as Metal does (and resets the GL state caches afterwards). Vulkan's `vkCmdBlitImage` copied X8R8G8B8's stored alpha (0x80 in the movie frames), which the game's draw then alpha-tested away: those textures now store alpha 1, as D3D reads it.
- **Movie sound stopping halfway** ([#30](https://github.com/PabloVSouza/typex2-recomp/issues/30)): `video_ffmpeg.c` took at most 8192 samples from `swr_convert` per decoded WMA frame, and these games' frames give more at 48 kHz (up to 30720 samples, 0.64 s). The rest stayed in the resampler, the reader reached the end of the file with most of the movie's sound still queued there, and the sound stopped (BlazBlue CS: at 37 s of an 82 s movie). It now drains the resampler after each frame, and the ring holds 4 s so that one large frame on top of the 1.5 s fill limit still fits. Affected, by scanning every game's movies: BlazBlue CS and CT, Persona 4 Arena (17 of 18), Arcana Heart 3, and Samurai Shodown (38 of 66); none of the KOF games or SSF4.
- **Samurai Shodown's start-up stop with OpenGL** (divide by zero at 0x485f30, about 1 start in 4, also in 0.10.7): the divisor is coins per credit, from the settings in `sv\CONFIG.BIN`. That file is missing, so the game tries it four times, and its file worker (0x4ab8e0, polling with `Sleep(0)`) could pair a new request's state with the finished job's last step. It loaded the step before the state, and an idle pass stored the old step back after the state had been taken. The job then reported done without reading, and `_aligned_malloc`'s buffer, zeros at times, passed the plain byte-sum checksum. Found with an in-memory event log (stderr logging changed the timing enough to hide it). Two byte patches (`lift.rs`) swap the loads and send idle passes straight to the `Sleep(0)`; 30 of 30 GL starts pass.
- **Arcana Heart 3's load pauses:** `X2_PROF` over a load on macOS put most guest samples in 0x416c50, an LZ decompressor compiled without optimisation (flag word of 16 bits, 16-bit literals or a 4-bit length / 12-bit offset copy). It is now `x2n_ah3_lz` (`NATIVE_SIGS`, matched on the whole 0x13c-byte routine): 4x fewer samples, frames 1000, 2400 and 6200 of a scripted run pixel-identical. On the tablet the profile of a 4.4 s frame then had 1,772 of 2,155 samples in `resolve_case`: each file opened in another case (`flashrom/bmp`, 3,351 files) listed the folder again through FUSE. `k32_file.c` now keeps up to 32 folder listings, sorted, reread when the folder's mtime changes, and looks names up by binary search. Tablet, same script: scene loads 0.18-0.65 s (were 0.8-1.6 s), fight start 2.6 s (3.6 s), where what remains is reading 77 MB from shared storage. Gouketsuji, Samurai Shodown and BlazBlue CS start with the new packs; the Mac's remaining pauses (0.2 s, 0.7 s) are mostly ReadFile.
- **Arcana Heart 3 playable:** a scripted run on macOS plays a whole match (round 1 to time, round 2, the computer's super move, GAME OVER). In the RetroArch core it reaches a fight on macOS (GL, `retro_host`, also closing it and opening Gouketsuji in the same session) and on the tablet (Vulkan): 16.5 ms a frame on average, about 5 ms of game work (9 ms at most), fight start 2.1 s. The core marks 15 of 120 frames late there, as many as Gouketsuji in the same RetroArch, so that is RetroArch's pacing.

## 2026-12-23: Guest setjmp / longjmp on 64-bit Windows

- Gouketsuji crashed on Windows at the first fight, reading guest address 4 in its task loop (0x46ABE0), which leaves tasks with MSVC's `_setjmp3` / `longjmp`. Each recompiled setjmp site saves a host jump buffer and the dispatcher longjmps there. On Windows that was clang's `__builtin_setjmp` / `__builtin_longjmp`, and on x86-64 Windows the builtin longjmp sets rbp to the frame address it saved (`rbp - 0x80` there), not to rbp itself. The resumed block reads its locals relative to rbp, so it got a wrong `X2Cpu *` and corrupted registers. The crash reports added in 0.10.4 and 0.10.5 pointed to the function, and disassembling the game DLL the launcher builds (llvm-mingw, `-O1`) showed the mismatch.
- Windows now uses the C runtime's `_setjmp(buf, NULL)` (MinGW's non-SEH form, `__intrinsic_setjmp` in UCRT) and `longjmp`, which restore the registers without unwinding, like libc's `_longjmp`. ARM64 Windows uses `__mingw_setjmp` / `__mingw_longjmp`.

## 2026-12-19: Discord Rich Presence

- The desktop player shows the game and the time played on the player's Discord profile, through the Discord app's local IPC (a Unix socket, a named pipe on Windows), written in C on its own thread (`runtime/src/discord.c`) rather than with Discord's proprietary SDK. Each game's descriptor now carries its title (`X2GameTables.title`, from the label chain in `runtime/CMakeLists.txt`). Off with `X2_DISCORD=0` or the launcher's Settings → General.

## 2026-12-19: Cabinets and arcade encoders without a fork

- A fork had changed the input code to fit its own stick; now the pad map fits any cabinet without code changes: `X2_PAD` takes coin (`k`) and Start (`s`) as targets, maps back, start, misc and the four paddles, and names the buttons of a controller SDL has no gamepad mapping for `b0`-`b31`. Such a controller opens as a plain joystick (hat or first axes as the stick); a gamepad's raw buttons count only where `X2_PAD` names them, and only when SDL reports no gamepad button for the same press.
- The RetroArch core's Select and Start follow `back` and `start` in the same map. The launcher's layout editor gained Coin and Start rows and reads raw buttons through Assign.

## 2026-12-18: Our own GLSL → SPIR-V compiler; no C++ left in the build

- `gfx/glsl_spv.c` (about 2,700 lines of C) replaces glslang in the Vulkan backend: a preprocessor, a parser and a SPIR-V 1.3 generator for the GLSL subset our translators and the backend's own shaders use (std140 / std430 blocks, push constants, samplers including shadow, structured control flow, user functions inlined at their calls, constant folding). The build no longer compiles any C++ of ours: the root project is C only, and the Android core no longer links libc++ (SDL still compiles its own few C++ files on Android).
- Verified offline against glslang: every shader dumped from the 14 games (plus the backend's DXT and overlay shaders), in every define variant, 3,143 modules: all pass `spirv-val --target-env vulkan1.1`, and the operation counts match glslang's (after inlining its output) except selects used for side-effect-free `?:`. RelaxedPrecision decorations match glslang's on every arithmetic operation of the mediump variants.
- On the tablet (Vulkan): KOF XII, XIII, XIII Climax, BlazBlue CS, KOF MI RA and KOF 2002 UM run their attract modes with no compile failure; KOF MI RA's movie matches the GL renderer. The SPIR-V cache moved to `vk-spv.pack` (the old glslang caches are deleted on load).

## 2026-12-18: The recompiler in Rust

- `x2recomp` (2,300 lines of C++) and the C++ tools (`arc`, `kofarc`, `lifttest`) are now Rust, in one Cargo workspace at the top of the repository (the launcher stays a separate Cargo project). The project's languages are C (runtime) and Rust (recompiler, tools, launcher back end), plus TypeScript for the launcher's front end. glslang, linked into the runtime for Vulkan, is the only C++ left, and it is third-party.
- A line-for-line port: Capstone through its raw C API (`capstone-sys`, which compiles the bundled Capstone 5.0.6 from source), the same maps and sets in the same order, the same format strings. Verified against the C++ build linked to the same Capstone: all 13 game and launcher executables give byte-identical `gen/` output (also with `--no-natives` and `--entry`), the lifter-test emitter writes identical `tests.c` files, and `lifttest` prints identical results for SSF4 AE's 2,362 tests with the same random inputs (`std::mt19937` ported). The `gen/` folders made by the earlier Homebrew Capstone 5.0.9 build are identical too.
- `kofarc` decrypts TXAC through the runtime's `txac.c` as before, finding the key itself (no `dirent.h` under MSVC); `arc` inflates with `flate2`. CMake runs cargo for each program and copies it to its old path (`build/recompiler/x2recomp`, `build/tools/arc`, ...), so the kit, CI and the docs keep their paths; `X2_FETCH_CAPSTONE` and the Capstone packages are gone.

## 2026-12-17: Console controller layouts by default

- Each game's default pad layout (`padmap.c`, the launcher's `controls.ts`) is now its PS3 / Xbox 360 version's, from the console manuals and guides: every KOF as KOF XII / XIII (A C on Square Triangle, B D on Cross Circle, L1 A+C, L2 B+D, R1 A+B, R2 C+D); BlazBlue CS's PS3 face buttons for BlazBlue CT / CS, Chaos Breaker and Samurai Shodown EoD (A B C D on Square Triangle Circle Cross); Persona 4 Arena's own (A B C D on Square Cross Triangle Circle). SSF4 AE's default already was the PS3 one.
- Not found for any console: Samurai Shodown Sen's and Dark Awake's (Chaos Breaker's PS3 port) full button maps, KOF '98 UM's and 2002 UM's shoulders; those games follow their family.

## 2026-12-14: Chaos Breaker's MIDI music (DirectMusic)

- Chaos Breaker plays its 38 BGM tracks (`sound/midi/NN.mid`) through DirectMusic 8; `CoCreateInstance(CLSID_DirectMusic)` failed, so the game ran silent apart from its sound effects (reported in [#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).
- The game's use, read from its code: `IDirectMusic8` (`SetDirectSound`, `GetDefaultPort`, `Activate`, `EnumPort`), the performance (`InitAudio`, `PlaySegmentEx`, `StopEx`, `CloseDown`, `GUID_PerfMasterVolume` for volume and fades), the loader (`GetObject` from memory) and segments (`SetRepeats`, whole-segment loops). Every track change tears all of it down and builds it again.
- `hle/dmusic.c` implements those objects with a sequencer on TinySoundFont (MIT, `tsf.h` / `tml.h`), mixed by `x2_dsound_mix` so music follows the audio clock. The SoundFont is GeneralUser GS 2.0.3, embedded in the game's library with `.incbin` (`x2/embed.h`) and pointed at by new `X2GameTables` fields; CMake and the launcher download it from the project's release asset and check its SHA-256.
- Levels measured with the new `X2_AUDIO_DUMP` WAV dump: at 0 dB the attract music peaked at +5 dBFS, about 10 dB over the fight sound effects; the synthesizer now renders at -12 dB (music around -21 dB RMS, peaks -6 to -10 dBFS at the game's default master volume of -3.7 dB).
## 2026-12-11: The data folder can move; Vulkan in the desktop RetroArch core

- **About → Data folder → Change…** ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15): settings and builds on the same drive as the games, kept across an OS reinstall):
  - `datadir.rs` resolves the folder: `X2_DATA`, then `portable.txt` beside the app (Windows: the launcher's folder; Linux: the AppImage's) for `data/` there, then the path in `data-folder.txt` in the default folder, then the default. `x2-player`'s `data_dir()` follows the same order.
  - Changing moves only the launcher's items (the web view's storage shares the default folder on Linux), copies across drives keeping LLVM's symlinks, drops `work/build` (CMake caches hold their path), then restarts the app. A target that already has a `config.json` is adopted without moving anything.
  - Unit test: move, refusals (foreign files, a folder inside the current one), adopt, move back. The player found a library and its settings through `data-folder.txt` under a scratch HOME and fell back to the default when the folder was missing.
- **Vulkan in the desktop RetroArch core** (Linux, Windows; a step toward a Raspberry Pi core):
  - The core's Vulkan path (RetroArch's negotiation interface, `gfx_vk.c` on its device) was Android-only by build choice. It is now built for Linux and Windows too (`X2_CORE_VULKAN`, on).
  - `gfx/vk_api.h`: with `X2_VK_LOAD` the core is compiled with `VK_NO_PROTOTYPES` and takes all 89 entry points it calls from RetroArch's `vkGetInstanceProcAddr` (at device creation, and again in `context_reset` for a fresh library instance). No Vulkan library is linked, so the core loads where there is no Vulkan driver. Headers: the system's, else Vulkan-Headers fetched.
  - The Linux core links libstdc++ statically (glslang is C++) to load on older distributions.
  - Cross-built for Windows here: the DLL imports no Vulkan or C++ runtime DLL and exports only `retro_*`. macOS and Android cores build unchanged. Not run in RetroArch on Linux or Windows yet.

## 2026-12-11: Games start without the launcher; two reports answered from the games' code

- **`x2-player "<game folder>"`** ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15), an arcade cabinet):
  - Without `--game-lib`, the player reads the folder's `game.exe` (base, size, entry), opens the libraries in the launcher's `work/games/*/lib/` until one matches, and applies that game's `x2.env` there. The file's lines don't override variables already set.
  - The launcher writes that file on every settings change, and at start for older settings. It is the Android `x2.env` plus `X2_FULLSCREEN`.
  - Tested on KOF '98 UM with a library built into a scratch data folder.
- **About → Add to PATH** (`player_path.rs`):
  - macOS / Linux: a marked script in `~/.local/bin`, plus a marked `~/.zprofile` line on macOS.
  - AppImage: the script runs the AppImage with `--x2-player`, and the launcher execs its own player.
  - Windows: the kit's `bin` on the user's Path, through PowerShell.
  - A unit test with a scratch HOME covers the script, the profile line and leaving foreign files alone.
- **KOF XII's DIFFICULTY works** ([#17](https://github.com/PabloVSouza/typex2-recomp/issues/17)):
  - It lives in a settings singleton at 0x6e7458 (+8: 0 EASY, 1 NORMAL, 2 HARD). That address came from diffing memory dumps of boots with and without the saved setting.
  - The arcade code sets the CPU level to `0.1 × (stage − 1) + 0.5 × difficulty`, clamped to 0..1. A traced fight on EASY read 0.0.
  - The setting survives SAVE & EXIT. In "versus" mode the game reads +0x24 instead.
- **Samurai Shodown EoD's blood** ([#16](https://github.com/PabloVSouza/typex2-recomp/issues/16)): GAME SETTING picks the menu with BLOOD only when `sv/CONFIG.BIN` loaded (the flag at 0x18aa9b0, set by the loader at 0x41e0b8). A fresh install shows it after the first SAVE & EXIT. With BLOOD ON a fight draws blood.

## 2026-12-08: KOF MI RA's hit sounds

- **One-shot buffers rewind at their end.** Reported as "some striking sound effects muted"
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)). The game duplicates each
  sound into a pool and plays the copies again with `Play` alone (6 `SetCurrentPosition`
  calls in a fight). `advance` (`dsound.c`) left a non-looping buffer that played to its end
  with its cursor there, so 70 of 133 plays in a scripted fight started at the end and
  stopped at once. DirectSound (and Wine) put the cursor back at 0: done here too; the
  fight's audio is 3.8 dB louder on average with the hits back.

## 2026-12-07: two players on one keyboard

- **Keys as pads.** The standalone player's keyboard was fixed (arrows and Z X C V for player
  1, only start and coin for player 2). Each player's keys now stand for a gamepad: directions,
  start, coin and the pad's ten buttons, which press what the game's pad layout says, so every
  game gets its buttons and a custom `X2_PAD` applies to the keys too. Keys are named by
  position as browsers name them (KeyboardEvent.code), so the launcher's Keyboard section
  captures them as they are pressed and saves `X2_KEYS` with what differs from the defaults
  (`keymap_init`, `platform_sdl.c`).

## 2026-12-07: resolution, aspect ratio and display mode for every game

- **SD modes.** Asked for 4:3 on a CRT ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15)):
  KOF XII picks 1280×720 or 640×480 from a byte of the I/O board's info (`0x6da3c4`), the same
  feature-list order that switches Samurai Shodown EoD. `X2_HD=0` now applies to every game;
  run on all 14, it gives 640×480 in SSF4 AE, both BlazBlue, KOF XII and Persona 4 Arena too.
  SSF4 AE and BlazBlue CT lay out a 4:3 picture (BlazBlue crops its art's sides); KOF XII
  draws its 16:9 picture between bars, BlazBlue CS and Persona 4 Arena a 5:3 one (as their
  1280×768). `x2_picture_height` (`boot.c`) gives each front end that band, generalising KOF
  XIII Climax's crop.
- **Aspect and display mode.** `X2_ASPECT` (stretch, 4:3, 16:9) in `gfx_present_fit`, which the
  three renderers share; `X2_DISPLAY_MODE` switches the display in full screen. The launcher
  shows each game's resolutions (`games.rs`), the RetroArch core has a Resolution option.

## 2026-12-06: the launcher reads game output whatever its encoding

- **Games froze when started from the launcher** once they printed a line that wasn't UTF-8:
  the launcher read their output with Rust's `lines()`, which fails on invalid UTF-8, and
  `map_while(Ok)` ended the reader. Nothing drained the pipe after that, so the game blocked
  on a later write. KOF '98 UM prints Shift-JIS at member select and froze at SAVE&EXIT in its
  test menu ([#14](https://github.com/PabloVSouza/typex2-recomp/issues/14)); started from a
  shell, it never did. `output_lines` (`lib.rs`) replaces invalid bytes instead, for the game
  and for the build tools.

## 2026-12-06: Gouketsuji's streamed sound

- **DirectSound buffers whose size isn't whole frames** play as a ring of bytes: Gouketsuji
  streams 22050-byte chunks into 56447-byte 16-bit stereo buffers at offsets taken modulo the
  size, so each wrap moves where frames start (by 3 bytes there). The mixer tracks that phase
  and reads frames across the end of the buffer; frame-aligned reads had turned the music into
  noise after the first wrap ([#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)).
  Buffers of whole frames (every other game) read exactly as before.

## 2026-12-05: volume textures

- **Volume (3D) textures** in all three renderers (GL `GL_TEXTURE_3D`, Metal `MTLTextureType3D`,
  Vulkan 3D images), D3D9 / D3D8 `CreateVolumeTexture` (LockBox, UnlockBox, GetLevelDesc) and
  D3DX's `D3DXCreateVolumeTextureFromFileInMemoryEx`. Uploads address slice z of level l as
  `z << 4 | l`, as cube faces do; the front end converts volumes to BGRA8 (or keeps RGBA16F /
  RGBA32F), so the renderers handle no compressed or 16-bit 3D formats. Persona 4 Arena loads
  one (128×128×8 DXT1) for some stages and crashed there without it
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).

## 2026-12-02: every game tested by hand on macOS and Android

- The maintainer played every supported game on macOS and in the Android app, except
  Samurai Shodown: Edge of Destiny (in progress); the docs drop the "scripted" and "not
  played by hand yet" notes. RetroArch statuses are unchanged.

## 2026-12-01: Persona 4 The Ultimate in Mayonaka Arena; XACT 3

- **XACT 3** (`hle/xact.c`): Persona 4 Arena's sound engine, created through COM. It reads
  the global settings (categories, variables), sound banks (simple and complex cues, sounds,
  tracks, play-wave events, wave and sound variations) and in-memory wave banks (MS ADPCM and
  PCM), and mixes the cues' voices into the DirectSound output. Layouts follow FAudio's FACT.
  Not yet: RPC curves, DSP, transitions, volume / pitch events, notifications, streaming banks.
- **Persona 4 Arena** gets past its sound start-up and its NESiCAxLive boot and plays its
  attract mode offline ("NESiCA can't be used"): its libnesys reads a status first in each
  reply (1 = ok: hello, global IP, network settings), takes a `card_id` key as a card (which
  leads to MSXML 4), and after the hello waits for the card state, request 0x2, answered with
  reply 0x106 (no card). Coin and start work, and character select shows (roster, profiles,
  timer) once two more requests are answered: game start (0x4, reply 0x110) and the income
  log (0x1d, reply 0x124 echoing the request's first 8 bytes); its scene waits for an empty
  NESiCA task queue. `CreateFontA` makes a real font (it was a stand-in handle, which left
  `GetGlyphOutline` without a font and the game with a `bad_alloc`).
- **Fights:** the character scripts are TXAC-encrypted and this dump has no
  `TypeXmulti/txac` key (KOF XIII Climax's key does not open them). TeknoParrot / OpenParrot
  and windowsarcadeloader carry the per-game service keys in their source; the project
  stores none (the maintainer's decision): the launcher downloads OpenParrot's source at a
  pinned commit, checks the key's SHA-256 and writes it into the game folder (`keys.rs`).
  With it the fights run with their HUD, commentary and sound (up to 8 XACT voices).
  Its panel is BlazBlue's (A B C D on SHOT1-4); Metal and GL draw character select alike.

## 2026-11-30: Chaos Breaker

- **Chaos Breaker** (Type X, 2004, `chaosbreaker`), the first game on Taito's own engine,
  runs on macOS: attract mode, coin / start, How to Play, character and order select,
  fights with working input, the test menu; Metal and GL draw the same frames. It needed
  two Win32 calls (`SystemParametersInfoA`'s work area, `SearchPathA`); Direct3D 8 runs
  over D3D9 as for KOF MI Regulation A, and the I/O board is JVS on COM2.
- Its panel is BlazBlue's (A B C D on SHOT1-4), so it joins that family in `padmap.c`, the
  core's stick presets and the launcher's layouts. KOF '98 UM FE, added earlier today,
  was missing from the core's KOF stick preset.

## 2026-11-30: The King of Fighters '98 Ultimate Match Final Edition; BMP files in D3DX

- **KOF '98 UM Final Edition** (NESiCAxLive, `kof98umfe`) runs: attract mode, the test
  menu, the NESiCA prompt, mode / member / order select and fights on macOS (Metal and
  GL), and a scripted fight at 60 fps in the Android app (Vulkan, about 3 ms of game work
  a frame). It is built like KOF 2002 UM and needed no new I/O: the FAST I/O board
  (`iDmacDrv32.dll`) for the controls, the NESiCA card reader on COM2, the nesys pipe
  client. Its Japanese text needed code page 932, as the other NESiCAxLive games.
- **BMP files in D3DX** (`image.c`: uncompressed 8, 24 and 32 bits). The attract mode
  crashed after about two and a half minutes on a call through address 0x410: the game
  loads its logo screens from 24-bit BMPs with `D3DXCreateTextureFromFileExA` and adds
  each result to a list without checking it, from an uninitialised variable. The failed
  loads put a stale pointer there, a palette texture the game released again later. KOF
  2002 UM loads the same files and had the same crash in attract mode (now fixed); KOF MI
  Regulation A, the other game with BMP names, loads them itself (frames unchanged).
- Found on the way: `X2_SHOT` keeps the game running after the last frame unless
  `X2_SHOT_EXIT=1` is set, and a run stopped with SIGTERM logs `ExitProcess(0)`; neither
  is the game quitting.

## 2026-11-26: Empty texture slots read transparent black (BlazBlue CT's Bang stage)

- **Black shapes on Bang's stage** (issue #7): the temple, the foreground posts and
  chains and the gears came out as black silhouettes on every renderer. Their pixel
  shader samples an overlay in sampler 0 (second texture coordinates) and the
  diffuse texture in sampler 1, and uses the overlay only where its alpha is above 0.
  The game leaves sampler 0 empty on these meshes; our placeholder for an empty slot
  was opaque black, so the overlay multiplied the colour to black. The placeholder
  is now (0, 0, 0, 0) in GL, Metal and Vulkan, which is what the cabinet evidently
  returns. Attract-mode shots of every game show no change beyond run-to-run timing
  (the old build, rebuilt, differs from itself just as much).
- `X2_DRAWLOG_PX=x,y` picks the pixel the GL draw log reports after each draw.

## 2026-11-26: Thread ids before the thread runs; the core replays on its own thread (Gouketsuji 60 fps in RetroArch)

- **KOF 2002 UM's boot hang** at server authentication (about 1 boot in 8): libnesys
  starts its pipe threads with `_beginthreadex(..., &entry->id)`, and each thread
  looks itself up in that table by `GetCurrentThreadId`. `CreateThread` wrote
  `*lpThreadId` after starting the thread, so a thread that ran first did not find
  itself and exited. `CreateThread` and the HLE `_beginthreadex` now create the
  thread suspended, write the id, then resume it. 16 boots out of 16 went through;
  every game's attract mode checked.
- **Gouketsuji in RetroArch: 60 fps** (was about 46 in fights). Three limits stacked:
  - **Replay in `retro_run`.** The core replayed the game's frames on RetroArch's
    thread, in series with its vsync wait in `video_cb` and its audio sync (4-6 ms
    replay + 4-8 + 4-6 ms). The Vulkan core now replays on its own thread
    (`X2_REPLAY_THREAD=0` for the old way); `retro_run` takes one replayed frame
    per call and copies it out under a lock shared with the replay. Two pitfalls
    on the way: the guest's clock counted replayed frames, which the thread
    replays at once, so the guest ran at twice the speed (it now counts frames
    given to the frontend, `gfx_clock_count_shown`); and taking every replayed
    frame at once, or counting one per `gfx_vk_run_frames` call when it replays
    two, lost the one-frame lead and went back to lockstep (30 fps).
  - **GPU.** About 146 render-target switches a frame (sprites built in a
    2048x1024 target at the game's resolution, then copied to the backbuffer): 15
    ms of GPU at 2x, too much beside RetroArch's own drawing. 2x adds no detail
    here, so the backbuffer defaults to 1x for this game (7-11 ms). A smaller
    render area cut the backbuffer passes from 6.2 to 3.8 ms on the Mali, but not
    the 2048x1024 ones (not pursued).
  - **The game's frame limiter** (15.78 ms after the previous frame) beat against
    RetroArch's clock: off in the core (`X2_LIMITER=1` keeps it); with it, fights
    ran at 18-24 ms a frame even with the replay thread.
  - SSF4 in RetroArch: the same share of late frames with and without the thread
    (two runs each); reset, close and switching games checked on the tablet.

## 2026-11-26: 0.7.0; Shift-JIS for the NESiCAxLive games

- **Code page 932** for KOF 2002 UM and Gouketsuji (`cp932.c`, a table generated
  once from the host's iconv): `GetACP`, `GetCPInfo`, `IsDBCSLeadByte`, both
  conversions, `GetGlyphOutlineA` and D3DX's `DrawTextA` and face names. KOF
  2002 UM's boot screen reads correctly; it shows that NESiCA's exclusive
  control failed, because the client reports no card (a card id would lead to
  MSXML 4).
- **Black weight on Android**: Gouketsuji asks for weight 900; the synthetic
  bold for it grows strokes by em / 9 (was em / 14).
- **RetroArch runs** on the tablet: KOF 2002 UM fights at 60 fps (1.9 ms of game
  work a frame). Gouketsuji runs at 40-58 fps: it waits on its own timer after
  each Present, in series with RetroArch's clock. Two frames in flight, and
  not waiting for the frame at all, were both worse (replaying the queued
  frames); left for after the release.
- 0.7.0 released: KOF 2002 UM, Gouketsuji, the core's settings and touch pad,
  the Vulkan barrier fix, OpenGL ES 16-bit textures.

## 2026-11-25: Touch-button layouts; the RetroArch core gets every setting, per game; OpenGL ES 16-bit textures

- **Touch buttons** (standalone and app): this project's layout, Neo Geo (A B C D
  in a row) or a custom pad of two rows of four (`X2_TOUCH_BUTTONS`, the
  launcher's game settings). The buttons moved nearer the screen's edge, COIN
  / START to the bottom middle (to the top when three or four columns leave
  no room).
- **The overlays are shared** (`overlay.c`): the FPS counter and the touch pad
  left `platform_sdl.c` unchanged (the standalone's GL frames are byte-identical),
  so the core draws them too: into RetroArch's framebuffer with GL, and with
  Vulkan by drawing its output image instead of copying it when overlays are
  queued (`gfx_vk_output`). RetroArch's pointer numbers touches by order, so
  each is matched to the nearest finger of the previous frame.
- **Out to the screen's edges.** RetroArch letterboxes the core's image, so
  overlays drawn into the picture ended at its edges. While the touch pad or
  the FPS counter shows, the core's image takes the display's shape (asked of
  Android through JNI: `getRealMetrics`, once a second for rotation), the
  picture centred in it, or at the top with the pad below when upright.
- **Core options** hold every setting of the app's game page. Per game without
  RetroArch's "Save Game Options": the core keeps `<saves>/typex2/<game>.opt`,
  pushes its values into the menu when the game starts
  (`RETRO_ENVIRONMENT_SET_VARIABLE`) and saves each change. Only the current
  game's custom touch slots are listed (eight per button family, labelled with
  the game's names). `x2.env` keeps the debugging switches; the core's settings
  win over it (`x2_env_override`, after `x2_boot` reads `x2.env` again).
- **OpenGL ES drew KOF '98 UM's sprites black.** Its palettes are A1R5G5B5
  textures, uploaded as `GL_BGRA` + `GL_UNSIGNED_SHORT_1_5_5_5_REV`, which
  OpenGL ES 3 rejects; the palette stayed empty. They (and A4R4G4B4) are now
  converted to `5_5_5_1` / `4_4_4_4` on upload. Found by dumping the
  palette texture (`X2_DUMPTEX`) on the tablet and on the Mac.
- `retro_host` got core options (`--option`, `--option-at`) and touches
  (`--touch`) to test it without RetroArch.

## 2026-11-25: The King of Fighters 2002 Unlimited Match

- **Second NESiCAxLive game the same day**, a TeknoParrot-format dump
  ([page](Game-KOF-2002-UM.md)). After 24 missing imports (OLE Automation,
  ANSI GDI fonts, named pipes, the debug D3DX), it would not start without the
  NESiCAxLive client: it retries the pipe `\\.\pipe\nesys_games` every second.
- **The client** (`hle/nesys.c`): a pipe whose overlapped reads stay pending
  until a reply exists. The boot sequence's requests and the replies they wait
  for came from the game's own code: its reply parser maps reply types to
  events, each boot state marks the event it waits for and calls a sender that
  pushes the request number. Empty payloads are enough (the game marks those
  events done whatever they say); an empty `card_id` keeps it away from its
  MSXML 4 requests.
- **Along the way:** the iDmacDrv32 functions are cdecl (the HLE's stdcall
  cleanup corrupted a saved `this`); waits on non-objects fail at once as on
  Windows; a blank glyph is 0 bytes, not `GDI_ERROR` (which became a 4 GB `new`
  and `std::bad_alloc`; `RaiseException` now names the C++ type and the guest
  call chain); the NESiCA card reader on JVS (`0x26`, `0x61`, `0x62`); its A B C
  D on cabinet SHOT1-4 (`kof_button` in `padmap.c`).
- Metal and GL frames identical; the other ten games unchanged. On the tablet:
  a scripted fight at 60 fps with about 1.3 ms of game work a frame.

## 2026-11-25: Gouketsuji Ichizoku Matsuri Senzo Kuyou; Vulkan write-after-write barriers

- **New game** (requested on Discord), the NESiCAxLive build (version 1.0.1,
  2011/12/1). From first run to fights in one day; details on
  [its page](Game-Gouketsuji-Matsuri.md):
  - 18 missing imports (wide-character file, registry and ini calls, file
    mappings, `d3dx9_39.dll`), then Taito's `iDmacDrv32.dll` I/O board, read
    as registers (`hle/idmac.c`): both nodes must read as linked or the game
    shows FAST IO INITIALIZE ERROR; one node per player.
  - Its task system leaves tasks with `longjmp`. The lifter pairs each call to
    MSVC's `_setjmp3` with a host `setjmp`; the dispatcher resumes there when
    the guest jumps back.
  - Everything is drawn with `ID3DXSprite`, the test menu with `ID3DXFont`:
    both are real now (`hle/d3dx_sprite.c`, `hle/d3dx_font.c`).
  - The opening movie: the sample grabber reported KOF XII's 1280×720 YV12
    whatever was asked (the game copied 720 rows into its 480-row texture,
    found with a store watchpoint), and `WaitForCompletion` said "done" at once.
  - Metal and GL frames are byte-identical; the other nine games' attract
    modes unchanged. On the tablet: scripted fights at 60 fps in the app.
- **Vulkan validation (#7):** `X2_VK_VALIDATE=1` runs Khronos' layer with
  synchronisation checks. On the tablet (the debug app with the layer in its
  data folder) BlazBlue CT showed WRITE_AFTER_WRITE: a `StretchRect` into a
  target still in `TRANSFER_DST`, and texture uploads in a row, got no
  barrier, since `transition()` records nothing when the layout doesn't
  change. `to_transfer_dst()` adds the write-to-write barrier; the layer is
  silent now through a fight, and CT still holds 60 fps with no late frames.
  NVIDIA's desktop driver may have been running those writes out of order.
- **Android packs carry the runtime:** a runtime fix needs the packs rebuilt
  and pushed; rebuilding the app (`x2app`) alone changes only the launcher.

## 2026-11-23: Released textures free their levels (BlazBlue CT crash)

- **Report (#6, Windows):** BlazBlue CT crashed after about 11,000 frames:
  `vm_alloc(00000000, 100020, heap-large) failed`, then a host fault on the
  NULL the game got back.
- **Reproduced on macOS:** used guest memory grew by about 300 MiB per
  attract-mode fight (1.25 GB by frame 27,000; the guest has 2 GB). The live
  large blocks came in pairs from one loader (`0x415750`): a texture and its
  system-memory staging copy, filled and copied with `UpdateTexture`.
- **Cause:** a texture's level surfaces are COM objects holding a reference
  from the texture and their pixels in guest memory. Releasing the texture
  freed the texture but never dropped that reference, so every level stayed
  alive. Every game leaked this way; CT loads each fight's textures anew.
- **Fix:** destroying a texture (or cube texture) releases its levels
  (`x2_com_release`), and a level frees its pixels when its last reference
  goes. A level the game still holds (`GetSurfaceLevel`) lives on. With save
  states in use the texture is kept as before and releases its levels when it
  leaves the keep list. CT now levels off at about 400 MiB over 30,000 frames.

## 2026-11-19: RetroArch input on Android, SSF4's text on Vulkan

- MP+MK (Focus Attack) failed in RetroArch with an arcade stick: the stick
  reports both buttons in one evdev report, but Android hands RetroArch one
  key event at a time and with Input Block Timeout 0 the second arrives 16-31
  ms later. 2 ms fixes it (a RetroArch setting, documented). `X2_PADLOG`
  against `getevent -lt` showed it; it now logs directions too, which showed
  super-motion misses came from the stick, not the frontend.
- Stray marks around SSF4's small text on Vulkan: the glyph cache is filled
  one letter at a time, and a new Vulkan image holds what a freed texture left
  in its memory (GL and Metal hand out zeroed storage). A texture whose first
  upload is partial is now cleared first. `X2_DXT_CHECK=1` (GPU DXT decode
  read back against the CPU decoder) ruled out the decoder on the way.

## 2026-11-18: Samurai Shodown: Edge of Destiny at 60 fps on Android (SD mode)

- The HD switch was not system switch bit 0: `main` tests bit 0 of the first
  function code in the I/O board's feature list (switch inputs, 0x01, so HD
  whenever the board answers). Listing the coin inputs first gives the SD
  mode, 640×480: about 11 ms of GPU time per fight frame on the tablet
  against 16.5 ms in HD, so fights hold 60 fps. SD is the Android default;
  `X2_HD` chooses.
- The Vulkan present cleared the swapchain image and blitted the game image
  into it. On the Mali-G57 that left a block of garbage in the screen tile
  where a 4:3 picture ends, and screen recordings of the movies showed single
  frames with the overlays over a black picture (clear without blit). The
  present is now one render pass: clear, the picture as a quad, overlays.

## 2026-11-18: Samurai Shodown: Edge of Destiny on Android, in the launcher

- **Launcher:** the game is listed (image size 0x3344000, entry 0x4d9fa0;
  `launcher.exe` has the same identity, `game.exe` is found first) with an
  8-button stick preset.
- **Buttons:** the test menu's INPUT TEST shows A B C R on cabinet SHOT1-4,
  BlazBlue's panel: the same default pad layout, R in place of D.
- **Vulkan shadow maps:** pixel 2D samplers read only through `x2_t2d` /
  `x2_t2dp` (`Sm3Info.samplers_shadow`) are `sampler2DShadow` in the
  `X2_SHADOW<n>` variant (pixel shader variant key bits 1-16), sampled with a
  compare sampler (linear when the depth formats filter). Metal uses the same
  mask: a sampler also read with an explicit LOD never becomes a depth2d.
  Every dumped shader compiles with glslang with and without the shadow
  defines.
- **Shadow map border:** the game sets the border to 1.0f's bits
  (0x3f800000), "lit outside the map"; read as a colour it was transparent
  black, depth 0, so the floor outside a square around the fighters was in
  shadow. Compare samplers take the border's red channel (the depth).
- **Android:** runs on the test tablet's Vulkan at 60 game fps, but the GPU
  needs about 16.5 ms per fight frame (the scene at 1152×648, ~9 ms), so the
  display drops frames.

## 2026-11-17: Samurai Shodown: Edge of Destiny's fights render

- **Stages:** they are `.X` meshes drawn with `ID3DXMesh::DrawSubset`, whose
  `SetStreamSource` call passed one argument short: the stride was garbage
  and every triangle collapsed. The mesh code's guest calls now count their
  arguments.
- **Fighters:** black silhouettes. Their shader adds a point light whose
  1/range constant is infinite when there is none; D3D9's `cmp` selects the
  other side, but the translation blended both and inf × 0 gave NaN. `cmp` /
  `cnd` are selects now (`mix` with a boolean vector; an MSL overload), and
  `pow(0, 0)` is 1 as on D3D9 hardware. 136 of the 774 dumped shaders
  change; all compile (Metal, glslang for Vulkan).
- **Effect state:** `Begin` without `D3DXFX_DONOTSAVESTATE` remembers each
  device state a pass changes, `End` restores it, as D3DX does.
- Every other game's attract mode checked again.

## 2026-11-17: Samurai Shodown: Edge of Destiny boots

- **New game:** `games/sse`, from `game.exe`. Attract mode, movies, coin,
  character select, story screens and fights run on macOS at 60 fps.
- **HD mode:** system switch bit 0 of the I/O board selects the HD monitor
  (1280×720) at start-up. The `game.exe` copies around have the JVS start-up
  call and its wait NOPed, so the switches were read before any poll; a
  `kPatches` entry restores them, and the emulated board sets the bit for
  this game. 1280×720 is now among the display modes.
- **D3DX meshes:** a binary `.X` reader and `ID3DXMesh`
  (`hle/d3dx_mesh.c`); 38 meshes load at start-up.
- **Fixes shared with other games:** `PrimitiveMiscCaps` no longer claims
  `NULLREFERENCE` (DXUT-style enumerations dropped the device); REF and SW
  devices are not available; `joyGetNumDevs` returns 16 as on Windows;
  `IDirectSoundNotify` shares its buffer's reference count (the game's
  re-query returned a freed object, which crashed into a texture); device
  swap chains. Every other game's attract mode checked; the shader
  translator's GLSL, ESSL and Vulkan output are byte-identical on all 774
  dumped shaders, MSL compiles.
- **Shadow maps (Metal):** a depth texture on a 2D sampler is read as
  NVIDIA hardware does, as a filtered compare of z (z/w) with the stored
  depth: a `depth2d` shader variant and a compare sampler.
- **Open:** the fight's main 3D pass is nearly black (vertex colours and
  constants look sane; the cause is still to find).

## 2026-11-17: Save states tested in RetroArch on Android

- **Tested** on the tablet, BlazBlue CT's attract fight: save 343-370 MB,
  pause about 20 ms, copy 230-270 ms; load pause 17 ms, restore 190 ms.
- **Load refused silently:** RetroArch serializes an "Undo Load State"
  backup right before each load, and the core refused any second operation
  within 0.5 s (meant for rewind and run-ahead). Now only a third within 1 s
  is refused, with a message.
- **One-second pause after movies:** the DirectShow feeder thread outlives
  the movie and had no stop point, so every state waited for the 1 s
  fallback. It now stops in its 33 ms sleep. A slow stop logs the thread
  that held it up.
- RetroArch compresses the file after a save (about 20 s for 343 MB on the
  tablet); Load State does nothing until then.

## 2026-11-16: Link-time optimisation; KOF XIII Climax holds 60 fps on Android

- **Found:** `X2_PROF` on the tablet, Climax fight on the Japanese temple
  stage. 9 % of the game thread was `f_0046c970`, `return this->field0`.
  The game was built unoptimised, so its hot paths are calls to one-line
  getters. Each call spills every register to `X2Cpu` and reloads them, and
  the generated files are separate C files, so nothing inlined.
- **ThinLTO** (`X2_GEN_LTO`, default on Android) inlines across them. The
  libretro core's per-game partial link (`ld.lld -r`) does the LTO.
  - Game thread on the same stages: street 15.3 → 12.7-13.9 ms, night
    market ~17.5 → 10.8-13.0 ms. Every stage tested is at 10.8-13.2 ms with
    under 1 late frame per 120.
  - SSF4 is about 1.5 ms lower; the other games are unchanged or faster
    (checked in fights on the tablet).
  - Eight LTO links at once swapped an 18 GB Mac for over an hour, so they
    run one at a time in a Ninja job pool. A full Android build takes about
    13 minutes.
- **Indirect calls:** `x2_lookup` plus `run` were the next ~8 %.
  - Indirect call sites now cache their last recompiled target (`X2_ICALL`:
    address and offset in one 64-bit word).
  - Most lookups turned out to be imports, about a million calls a second in
    Climax (`InterlockedExchangeAdd`, `D3DXVec4Transform`, D3D9 methods).
    They are now dispatched before the table is searched, and `x2_lookup`
    left the profile.
- **SSF4's remaining late frames** (1-7 per 120 on the tablet), with the new
  `X2_PROF_SLOW=18`:
  - In those 18-42 ms frames the game thread waits rather than works: in
    its `Sleep(0)` spin (`f_00743180`), in Present for the renderer, and
    on a critical section.
  - Its audio mixer (TIME_CRITICAL) shares the two fast cores with the
    game and render threads. Moving it off them (`X2_PRIO=0`) doubled the
    slow frames (146 vs 63, 93 vs 44 per run), so it stays.
  - Nothing cheap is left there.
- **Save states:** contended `EnterCriticalSection` recorded its call chain
  every time. It now does so only once states are used in a run.

## 2026-11-16: Save states

- **Method** (`savestate.c`, [Architecture](Architecture.md#save-states)):
  every guest thread stops at a reproducible point.
  - The presenting thread stops in Present; the others stop where they wait,
    once it has stopped.
  - Then guest memory, the threads' registers and the runtime's state are
    saved or restored.
  - A thread's host stack (one C frame per guest function) can't be saved.
    A load therefore requires the same chain of generated-code return
    addresses in every thread: the same screen.
  - Host objects (textures, sound buffers) belong to the run. Ones released
    after a state are kept as zombies so a load can revive them.
- **Found on the way:**
  - KOF XII creates and frees about 6 textures a second in fights.
  - KOF XIII and Climax open files and start loader threads at a round's
    end, so files and sync objects are restored by path and offset.
  - SSF4's multimedia timer thread idles in a host loop, which needed a
    stop point.
  - KOF '98 UM presents inside a critical section and needs its timer
    thread's tick for the frame. So the presenting thread stops first, and
    may hold sections; threads blocked on a section count as stopped.
- **Result:** in scripted fights, saves and loads work in all eight games:
  - states take 55 MB (KOF '98 UM) to 540 MB (BlazBlue CT);
  - saving takes 50-250 ms and loading 30-300 ms;
  - RetroArch's `retro_serialize` path was checked with `retro_host --state`.

## 2026-11-16: KOF XIII starts in English

- **Found:** the language is an owner setting the Lua scripts read through
  `OwnerSettingLanguage` (`0x49afa0`): a static at `0x77503c` set by the
  defaults routine `0x43faf0` (0 Japanese, 1 English(US)) before the saved
  settings are read over it.
- **Fix:** a byte patch in the lifter turns the default's zero store into
  `mov [0x77503c], ecx` (1); the neighbouring zero store it replaces wrote
  BSS that nothing touches earlier. A fresh start (no `sv/`) shows LANGUAGE:
  ENGLISH in the test menu and "INSERT COIN" in attract mode, where the
  unpatched build showed "0 CREDIT(S)". The pattern matches only XIII (not
  Climax or XII).

## 2026-11-16: The launcher is the Android app; game packs

- **What:** the Android app is the launcher built with Tauri
  (`launcher/src-tauri/gen/android`, package `com.typex2.recomp`, debug
  builds `.dev`). SDL's activity runs games in a `:game` process with
  `libmain.so` and `libSDL3.so` from the new game-less `x2app` target. The
  app holds no game code: `libmain` loads `files/packs/x2-<size>-<entry>.so`,
  named after the game's PE identity, built by the `packs` target (the
  launcher's "Game packs for the Android app" export) and pushed by Send to
  device into `TypeX2/packs` on shared storage (not `Android/data/<app>`: a
  folder adb creates there before the app first starts is unreadable to
  the app, and file managers can't open it), which the app moves into
  private storage. The old all-in-one APK (`tools/android` packaging, a Java
  settings screen tried the same day) is gone.
- **On Android** (`android.rs`): the library is ES-DE's `ROMs/arcade`
  (existing `x2.env` lines become the settings), Play writes `x2.env` and
  starts the game activity through JNI, Export and Build tools are hidden,
  and the window is immersive with our icon on the splash.
- **Feasibility first:** a game library dlopened from the app's files
  directory (writable, not the APK) runs KOF XII at 60 fps on Android 16.
- **Tested on the tablet:** all eight games found; KOF XII played from the
  app and from an ES-DE-style intent; its `x2.env` written unchanged.
- **Unsupported games** are listed by folder name (`other-<size>-<entry>`
  ids), on both platforms.

## 2026-11-16: Targeted wakeups; KOF XIII Climax is stage-bound on Android

- **Found:** in a Climax fight on the tablet, `X2_PROF` showed its 13 job
  threads in `wait_many` at ~60% of a core each: every wait shared one
  condition variable, so each SetEvent / ReleaseSemaphore woke every waiting
  thread to re-check and sleep again.
- **Fix:** a blocked thread waits on its own condition variable, listed with
  its handles; a change wakes only the threads waiting on that object
  (`X2_WAKE_ALL=1` restores the old behaviour for comparisons). No game
  regressed: BlazBlue CS 15.2, CT 14.9, KOF '98 UM 14.3, KOF XII 17.2, KOF
  XIII 14.4, KOF MI 14.6 late frames per 120 in fights.
- **Climax is not fixed by it.** A first comparison (46-74 late frames per
  120 before, 13-17 after) put a heavy stage against the light green one.
  Climax picks stages at random, and identified by screenshot: the green
  stage holds 60 fps (13.8-14.5 late per 120); the temple, street, cage and
  Japanese-temple stages run at about 50 (39-62 late, game thread
  16.5-18.2 ms) with either kind of wakeup (temple: 61.8 broadcast, 59.1
  targeted). The 0.1.1 notes claimed otherwise and were corrected.
- **SSF4** also varies with the stage (game thread 14-15.5 ms): 15-28 late
  frames per 120, about the same with either kind of wakeup.
- **Lesson:** games that pick stages at random need the stage identified
  (screenshot) before two runs are compared.

## 2026-11-15: The guest's clock advances a frame per Present

- **Found in real fights on the tablet** (scripted to the fight and checked
  with screenshots): BlazBlue CS had 21-41 late frames per 120, CT 31-40,
  though output averaged 60 fps. The game thread's frames sat at 16.7-17.9 ms
  even on menus: like SSF4 and KOF MI, the BlazBlues spin on their own timer
  until 1/60 s has passed since their last frame, and that limiter beat
  against the runtime's pacing (the libretro frontend's clock, or the
  player's own 60 Hz): whenever the spin ended just after a tick, the frame
  missed it.
- **Fix, for every game:** the guest's clocks (QueryPerformanceCounter,
  timeGetTime, GetTickCount) advance at least 1/60 s from one Present to the
  next. When Present returns, a frame's worth has already passed for the
  game, its spin ends at once, and the runtime alone sets the pace. Over time
  the clock stays at real speed (SSF4's round timer drops 5 s per 300 frames).
  `X2_FRAME_CLOCK=0` turns it off.
- **Measured in fights after it:** BlazBlue CS 13-18 late frames per 120, CT
  15, KOF MI 14.6, KOF '98 UM 13-23, SSF4 14-16, the level of RetroArch's own
  jitter; the BlazBlues' game-thread frames went from 16.7-17.9 ms (spinning)
  to 10-14 ms (work).
- **Scripts:** KOF MI needs three characters with their colours and the order
  (A, B, C) to reach a fight; BlazBlue CS's presses land on its button
  configuration panel, and the select timer picks for it.

## 2026-11-15: Known issues: fonts and BlazBlue CT's fight start

- **KOF XII's credit counter (macOS):** the counters are laid out for
  FOT-Matisse's digits; Hiragino Sans W8's (0.77 em) pushed the left
  counter's second digit out. Ultra-bold faces now map to W7 (0.74 em).
- **Bold text on Android:** bold faces were only emboldened as bitmaps, and
  KOF XII asks for outlines (`GGO_NATIVE`), so its heavy text came out in the
  regular weight. Outlines now grow as FreeType's `FT_Outline_Embolden`
  does. Checked on macOS with the stb backend and Hiragino W3, then on the
  tablet. (The note blamed KOF XIII, which draws no GDI text.)
- **BlazBlue CT's fight start, measured on the tablet** with `X2_PACELOG`'s
  slow-replay breakdown and `X2_PROF`:
  - `vkAllocateMemory` took ~25 ms per 64 MB block, five blocks in one replay
    (128 of 140 ms of texture creation). The recorder now announces textures
    as the game creates them (`gfx_tex_create_hook`), and a thread allocates
    their blocks while the game is still loading.
  - Queued (lazy) uploads copied their data, 100+ MB, into fresh allocations;
    they now point into their frame, kept alive by `Frame.refs` as in GL.
  - On the game's side, ~230 ms went to growing the frame's command buffer:
    with the instance heap a large `realloc` copied. It now uses `mremap`, and
    large command buffers are kept for the next load (`MADV_FREE` past
    64 MB). File opens no longer `access()` first (a FUSE round trip on
    Android's shared storage).
  - Result: the renderer's worst frame at fight start went from 226-252 ms
    to 31-92 ms. The game's loading frame takes 0.3-0.6 s depending on the
    stage, now mostly the game's own work.
- **RetroArch Reset (Vulkan):** the game restarts in a fresh instance, as a
  switch does. RetroArch keeps its device across a reset, so the running
  instance destroys its objects and frees their memory (`gfx_vk_release`),
  the new one takes the context over (`retro_x2_takeover`) and the old one
  forwards RetroArch's context callbacks to it. Tested on the tablet: KOF XII
  reset twice, then SSF4 reset once; memory stays level and closing gives it
  back. OpenGL still says Reset isn't supported.
- **KOF MI on Android:** a scripted run (`X2_INPUT`, as far as the pre-fight
  scene: it doesn't pick three characters and their order) ran at 57-60 fps with
  a third of the frames late: the main loop paced itself by `timeGetTime`
  against the display's clock. A byte patch runs one frame per pass; late
  frames went from 25-51 to 12-17 per 120. `mmioOpenA` now reads from
  memory (the game opens a WAV per sound played; each open is a FUSE round
  trip). KOF '98 UM's standalone app ran a scripted fight at 60 fps.
  A full KOF MI script (three characters with their colours, the order with
  A B C) then reached real fights: 59.5-60.5 fps, 13-17 late frames per 120;
  loads of ~1 s at the fight start and 0.3-0.5 s per next team member, mostly
  the game's own.
- **Left (fixed 2026-11-16):** a full upload ring waited for the GPU (76-88 ms once, around
  character select); spilling into a second staging buffer would avoid it.

## 2026-11-15: RetroArch switches games without a restart

Closing a game in RetroArch and loading another used to be refused ("restart
RetroArch"): guest threads cannot be stopped and the runtime's state is
global, so a second game could not boot in the same library instance.

- **One instance per game:** the core RetroArch loaded runs the first game;
  each later game runs in a fresh instance of the same file
  (`android_dlopen_ext` with `ANDROID_DLEXT_FORCE_LOAD` on Android, a
  temporary copy elsewhere), with its own globals. The `retro_*` entry points
  forward to it. The environment is restored before each game, so one
  game's `x2.env` does not carry over.
- **What a closed game gives back:** its 4 GiB guest space is remapped
  inaccessible (pages freed), and on ELF platforms its large heap blocks
  too: the core links with `--wrap=malloc,...` (`runtime/src/heap.c`), blocks
  of 256 KiB or more are mapped one by one and released at unload. Parked
  threads that wake up later fault on the released memory and stay parked
  (threads started with `x2_spawn` are told apart from the frontend's).
- **Measured on the tablet** (KOF XII, BlazBlue CT, SSF4, KOF XII,
  BlazBlue CT, SSF4 in one session): 67-80 MB released per game, 4-19 MB of
  small blocks stays; RetroArch was at 320 MB after the sixth game, against
  750-1100 MB while one plays.
- **Launched by ES-DE**, RetroArch ends its process when the game closes
  (and with `quit_on_close_content`), so that path always started fresh.
- **Testing:** `retro_host --next <content>` closes and reopens the core
  between contents as RetroArch does.

## 2026-11-14: First-play shader stalls: Metal batches, Android app cache

First plays on the Mac stalled for up to 2 s at a time: Metal compiled each
shader at the first draw that used it, and Apple's compiler takes 100-450 ms
per shader (macOS caches compiled libraries by their exact source, so a first
play compiles every one). Measured over 75 s of SSF4's attract mode with an empty cache
(`X2_MTL_COLD=1`, `X2_PACELOG=1`):

| | stall time | stalls ≥ 200 ms |
|---|---|---|
| before | 39.7 s | 60 |
| unused texture overloads dropped | 19.3 s | 72 (shorter) |
| batches at creation | 9.2 s, 8.4 s of it in the first 10 s | 7, all at boot |

- **Smaller shaders:** the MSL prelude carried sampling overloads for every
  texture type; instantiating them was 300 ms of a 450 ms compile.
  `sh_msl_prune` keeps those a shader can call (GLSL / Vulkan output
  unchanged; all 709 shaders of the eight games pass the Metal compiler).
- **Batches:** shaders are compiled as the game creates them, on its loading
  screens, 64 to a library (each in its own namespace, pixel shaders also
  with the alpha test), on two background queues. 100 shaders compile in
  0.8 s instead of 24. Games create shaders in the same bursts every run, so
  later runs hit macOS's cache: SSF4's boot stalls went from 8.3 s to 0.1 s
  on the second run. A draw needing a shader of an open batch compiles it at
  once.
- **Left:** new pipelines still cost 5-45 ms each (about 20 when a fight
  scene first appears, 250 ms in all, even with macOS's cache).

**Android (Vulkan):** the standalone app kept no shader or pipeline cache:
its cache folder came from `HOME`, which Android does not set. It now uses
the app's files folder: SSF4's second run went from 2.1 s of pipeline
stalls in 80 s to 0.1 s (the RetroArch core had its cache already). On a
first play, a draw missing its pipeline now has the rest of its frame
scanned and every missing pipeline built together (keys predicted from the
recorded draws: all 65 of the first scenes' were used). The Mali-G57
driver compiles them one at a time even on four threads with caches of
their own, so a first play still costs about 1.2 s at boot and 0.5 s when
a new scene first appears.

## 2026-11-14: CI, Linux and Windows builds, versioned releases

- **CI** (`.github/workflows/ci.yml`): the recompiler, tools, runtime and
  x2-player build on Ubuntu 24.04, macOS and Windows (MSYS2 CLANG64) on every
  push; the version must be the same in every file.
- **Linux and Windows standalone:** Vulkan by default (glslang fetched as on
  Android), GL as the fallback; SDL3 built from the pinned release where the
  system has none.
- **Windows port:** the guest space with VirtualAlloc, faults through a
  vectored handler, game libraries with LoadLibrary against x2-player's import
  library, GL 2+ through pointers (opengl32 has 1.1 only), POSIX stand-ins
  (`compat_win`: pread/pwrite at an offset, time functions, fnmatch, disk
  space), binary file mode by default. The launcher downloads llvm-mingw as
  its compiler there. Built in CI; not yet run with a game.
- **Releases:** `tools/version.sh` keeps the version in step; `CHANGELOG.md`
  gives each release its notes; a `v*` tag builds the launcher with its kit for
  the three systems (`.github/workflows/release.yml`) and publishes it.

## 2026-11-14: DXT on the GPU and lazy uploads (Vulkan)

- **Cause of BlazBlue CT's fight-start pause:** the fight loads ~900 textures,
  over 100 MB, in one frame. The tablet has no S3TC, so DXT was decoded on the
  CPU, and the burst overflowed the upload ring, which then waited for the GPU.
- **DXT decoded on the GPU:** the blocks go up as they are and one pass per
  upload decodes them into the mip level with gfx_dxt_decode's integer maths:
  BlazBlue CT and KOF XIII frames are pixel-identical to CPU decoding.
- **Lazy uploads:** uploads to textures no draw has read yet wait in a queue;
  a texture's own wait is cleared when a draw or blit reads it, and the rest
  trickle up 4 MB a frame.
- **Result:** the worst replay stall at fight start went from 0.5-0.6 s to
  about 0.25 s. Still a pause, smaller.
- **Blinking floors (fixed):** on some BlazBlue CT stages a walkway vanished
  every other frame with Vulkan on the tablet. The game issued the same draws
  every frame; a render pass resuming a target that the previous pass had
  stored, with no layout change between, had no barrier, and Mali loaded the
  tiles before they were written. Passes now wait for the earlier stores in
  that case: on Arakune's stage a recording went from 97 blinks to none, and
  SSF4's GPU time is unchanged.

## 2026-11-14: No more shader hitches on Vulkan

- **Cause:** pipelines are made at the first draw that needs them. With warm
  caches the driver's part was fast, but reading each shader's SPIR-V from its
  own file on Android's shared storage cost milliseconds per file, and shaders
  never seen on the device were compiled by glslang right then (up to 280 ms):
  the hiccups on new hit effects. SSF4, 150 s of attract mode: 95 pipelines
  over 2 ms, the slowest 291 ms.
- **Fix:** SPIR-V lives in one pack file read at start (`vk-spirv.pack`, older
  per-shader files moved in once), and every shader's common variant is
  compiled when the game creates it, during loading. Same run: no pipeline over
  2 ms; the vertex variant for integer inputs and alpha-tested pixel variants
  are still made at first use.
- **SSF4 on Vulkan:** 10 minutes of attract fights average about 12 ms of GPU
  time a frame on the Galaxy Tab A11 and hold 60 fps; the 50-55 fps stages were
  OpenGL's.
- **Debugging:** the Vulkan stats line counts new pipelines and their time;
  any over 2 ms is logged with its shader split.

## 2026-11-13: Metal is the default on macOS

- **Default renderer:** the standalone app renders with Metal on macOS;
  `X2_RENDERER=gl` selects OpenGL, which is also the fallback without a Metal
  device. All eight games' regression frames match GL (movie and fade frames
  vary from run to run on either renderer).
- **Overlays:** Metal draws the FPS counter and touch controls too.
- **Touch buttons per game:** SSF4 gets six (LP MP HP over LK MK HK) and
  BlazBlue's A-D press its own buttons (they pressed KOF's, so B was D).
- **Tools on every backend:** `X2_SHADER_DUMP` moved into the shared recorder;
  `X2_GPUTIME=1` reports Metal's GPU time per frame.

## 2026-11-13: Vulkan is the default on Android; KOF MI on the tablet

- **Default renderer:** the RetroArch core and the standalone app render with
  Vulkan on Android; `X2_RENDERER=gl` in `x2.env` selects OpenGL ES. The app
  falls back to OpenGL by itself on devices without Vulkan 1.3.
- **Sweep (RetroArch on the tablet, GL against Vulkan):** every game runs at
  60 fps on both with no errors. GPU time per frame is close to GL's in the
  light games (BlazBlue CT, KOF XII, XIII Climax, '98 UM) and 18% lower in
  SSF4's fights.
- **KOF Maximum Impact Regulation A on Android:** the opening movie and
  attract mode run at 60 fps in RetroArch and the app, on Vulkan and on GL.
  Fights not played yet.
- **Fix:** CPU uploads into a BGRA render target (KOF MI's movie overlay) had
  red and blue swapped on Vulkan, where render targets are RGBA8.
- **Overlays on Vulkan:** the app's touch controls and FPS counter are drawn
  by the Vulkan present too (they were GL-only), so the app keeps them with
  Vulkan as the default.

## 2026-11-13: Vulkan backend on Android

- **`gfx_vk.c`** (`X2_RENDERER=vulkan`, Android standalone app), developed on the
  Galaxy Tab A11 (Mali-G57, Vulkan 1.4 driver):
  - dynamic rendering, push descriptors, dynamic depth / stencil / cull state;
  - shaders: a Vulkan GLSL output of both translators, compiled to SPIR-V on
    the device by glslang;
  - clears of a whole target become load ops; passes without depth tests
    leave the depth buffer alone; barriers name the exact stages.
- **Correctness:** KOF '98 UM's frames are pixel-identical to GL on the Mac;
  KOF XIII's to GL on the tablet. SSF4, KOF XII and BlazBlue CT match GL apart
  from timing (fades, animation).
- **In RetroArch:** the core negotiates its Vulkan device with RetroArch (the
  features the backend needs) and hands each frame over with `set_image`;
  `X2_RENDERER=vulkan` in the game's `x2.env` selects it. SSF4 runs 59-60 fps
  except a few fight scenes (GPU 16.6 ms against GL's 13 ms); KOF '98 UM 60 fps.
- **Speed (SSF4 on the tablet, RetroArch):** passes overlap now (a sampled texture
  only holds back pixel shaders), render targets are RGBA8 like GL's. Fights:
  10.5 ms of GPU time per frame against GL's 13 ms (the intro 10 against 11.6),
  60 fps throughout. `X2_GPUTIME=2` gives GPU time per render target on Vulkan
  too.
- **Caches:** compiled SPIR-V and the pipeline cache are kept in the shader cache
  folder (with GL's program binaries). Compiling during BlazBlue CS's opening
  movie had starved its decoder of CPU time (blocky frames on the first run).
- **Fair comparison:** fights are random stages, so GL and Vulkan are compared on
  runs whose scene sequences match: fights 10.4 ms against 12.7 (18% less GPU
  time), the intro 10.2 against 11.4; light UI scenes 2.0 against 1.66.

## 2026-11-13: Metal backend

- **Shaders in Metal Shading Language:** both D3D shader translators also
  write MSL. All 705 shaders the eight games create in the regression runs
  compile with the Metal compiler, warnings included; the GLSL output is
  byte-identical to before.
- **Renderer split:** recording (`gfx_record.c`) is separate from the GL
  replay, so other backends replay the same frames.
- **`gfx_metal.m`** (`X2_RENDERER=metal`, macOS standalone): every
  deterministic regression frame of the eight games is pixel-identical to GL.
  The frames that differ are movies and animations caught at different
  moments.
- **Next:** Metal by default on macOS after more play-testing, then the
  Vulkan backend for Android, Windows and Linux.

## 2026-11-13: The launcher

- **Desktop app** (`launcher/`, Tauri):
  - a library of game folders, recognised by their executables;
  - per-game settings;
  - Play / Stop with the game's output in a log.
- **Builds on the user's computer:**
  - games are recompiled into a library that `x2-player` loads;
  - RetroArch cores and the Android app are exported through the CMake build.
- **Build tools downloaded on demand** (clang, CMake, Ninja, the Android NDK)
  into the launcher's folder, checked against their published checksums.
  The downloaded clang needs no OS SDK (`runtime/include/sdkless/`).
- **Verified on macOS:** a KOF '98 UM library build, pixel-identical to the
  CMake build, and an Android core export using only downloaded tools.

## 2026-11-13: KOF Maximum Impact Regulation A playable

- **Direct3D 8 layer** over the D3D9 implementation (declaration-token vertex
  shaders, sampler states via texture stage states, state blocks).
- **DirectDraw YUY2 overlay** for the opening movie (`hle/ddraw.c`).
- **Recompiler:** extra code sections are discovered; MMX / SSE2 saturating,
  averaging, multiply-add and pack instructions; 16-bit `pushf` / `popf`.
- **Runtime:** drive-relative paths; released surfaces are freed.

## 2026-11-13: KOF Maximum Impact Regulation A started

- **C runtime as a DLL:** `MSVCR80.dll`'s 93 imports implemented
  (`hle/msvcrt.c`). The loader binds data imports such as `_acmdln`.
- **Other Windows pieces:** `mmio*` file I/O for its WAVs (`hle/mmio.c`),
  window / GDI / `lstr*` stubs, `D3DXCreateTextureFromFileA`.
- **Status:** the game starts its threads, opens JVS and creates its window,
  then needs Direct3D 8, its renderer. That layer is next.

## 2026-11-13: KOF '98 Ultimate Match, the first Type X game

- **Running on macOS:** attract mode, team select and fights with full
  stages and sound.
- **Fixed-function pipeline:** generated vs_2_0 / ps_2_0 shaders for
  `SetFVF` draws and texture stage states (`gfx/ffp.c`). Draws with a vertex
  shader but no pixel shader, which were skipped before, now render too.
- **Pre-transformed (XYZRHW) vertices** skip the bound vertex shader, as in
  D3D9.
- **Threads and sync:** thread stacks are freed when a thread ends, and
  `PulseEvent` releases the threads waiting at that moment.
- **Executable:** found as `game.exe` or `launcher.exe`. The 16:9 crop only
  applies to KOF XIII Climax, so true 4:3 games keep their full frame.
- **On the tablet:** KOF '98 UM at 60 fps in RetroArch, five minutes without
  a stall. That needed reusable timer threads: one-shot timers exhausted the
  handle table. BlazBlue CT's crash fix is confirmed over three full scripted
  fights; its load pauses are now 0.3-0.5 s.

## 2026-11-13: BlazBlue CT on Android

- **On the tablet:** 60 fps in attract mode and fights in RetroArch. Load
  pauses of 0.3-0.7 s at character select and fight start remain.
- **Sprite decoder:** CT's own sprite RLE expander became a native;
  pixel-identical.
- **Effects:** D3DX texture parameters start NULL. CT drew before setting
  one, which crashed on the tablet at fight start. The fix still needs a
  tablet check.
- **Docs:** this documentation set, with status for the whole Type X and
  Type X2 libraries.

## 2026-11-08: BlazBlue Calamity Trigger

- **Running on macOS:** attract mode, character select and fights.
- **Recompiler:** flag importers for MSVC `/RTC` checks; discovery no longer
  loops on rejected gaps.
- **I/O board:** JVS answers CT's I/O-board controller handshake.
- **Threads:** a thread that suspends itself now blocks.

## 2026-11-08: BlazBlue Continuum Shift

- **Graphics:**
  - compiled D3DX effects (fx_2_0 parser, preshader VM, `ID3DXEffect`);
  - ps_1_x shaders;
  - `StretchRect` as a GPU blit.
- **Opening movie:** through the game's own DirectShow renderer filter.
- **Controls:** per-game 8-button layouts and player-2 scripted input.
- **Android:** sprite RLE native, BGRA swizzle uploads and `UpdateTexture`
  from the source: the worst pause went from ~430 to ~230 ms. Quit is clean.
- **Project setup:** lint configuration (`.clang-format`, `.clang-tidy`,
  `tools/lint.sh`), `CLAUDE.md` / `AGENTS.md`.

## 2026-11-07: Super Street Fighter IV Arcade Edition

- **What SSF4 needed:** D3D9 shader assembly, multiple render targets,
  Winsock stubs, and a frame-limiter patch.
- **Android speed-ups:**
  - one frame in flight;
  - alpha-test shader variants;
  - fp16 pixel shaders;
  - RGB565 for DXT1;
  - thread priorities.
- **Profiling switches:** `X2_PROF`, `X2_CSPROF`, `X2_GPUTIME`, `X2_AB`.

## 2026-11-06: RetroArch core, Android, KOF XIII Climax

- **RetroArch core:** a libretro core holding every game, a shared boot path,
  and the `retro_host` test frontend.
- **Android:** the stb_truetype font backend, a touch overlay and ES-DE
  integration.
- **Climax:**
  - flags carried out of MSVC CRT x87 helpers (fixed `sin`);
  - 2× backbuffer with a 16:9 crop.
- **Controls:**
  - KOF button numbering checked in the I/O test;
  - FBNeo-compatible pad layout;
  - hold Select for the test menu.
- **Load pauses:**
  - deferred texture uploads;
  - natives for zlib and a byte-fill loop.

## 2026-11-05: First release

- **Recompiler:** discovery and the x86 → C lifter.
- **Runtime:**
  - Win32, D3D9 and DirectSound;
  - DirectShow movies through FFmpeg;
  - the JVS board;
  - the GL renderer.
- **Games:** KOF XII runs attract mode and gameplay at 60 fps on macOS; KOF
  XIII Climax in bring-up.
