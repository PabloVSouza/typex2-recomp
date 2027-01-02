# Arcana Heart 3 LOVE MAX SIX STARS!!!!!!

![Arcana Heart 3 LOVE MAX SIX STARS!!!!!!, running in typex2-recomp](images/ah3.jpg)

| | |
|---|---|
| Board | Type X2, NESiCAxLive (Examu; this build: version 1.51, December 2014) |
| `games/` id | `ah3` |
| Status | **Playable** on macOS and in the Android app: attract mode with its opening movie, coin / start, title, character and arcana select, story, whole matches with sound (rounds, a super move, GAME OVER), the test menu (in Japanese). Fights run at 60 fps on the test tablet, about 6 ms of game work a frame in the app (Vulkan), and in the RetroArch core (a scripted fight there, also in the macOS core). |
| Executable | `game.exe` (74 MB; TeknoParrot-format dumps work) |
| Tested SHA-256 | `3e532387ceee5cd46c7bd98886db6de5326fb64f28ce7b54c64c7a87bbfdcaee` (`game.exe`); see [tested executables](Game-Status.md#tested-executables) |
| Resolution | 1280×720 |

## Controls

A B C D (weak, medium and strong attack, homing) on cabinet SHOT1-4, as
BlazBlue, and E on SHOT6: the test menu's INPUT CHECK draws A B C over D and E,
D under A and E under C (SHOT5 is not read). Pads get BlazBlue's layout with E
on R1; `X2_PAD` uses the numbers 1-4 and 6. The test menu opens with the test
switch (F2, or hold Select). [Controls](Controls.md).

## What it needed

- **XACT 3.5** (`hle/xact.c`, written for Persona 4 Arena's XACT 3.3): the 3.5
  engine's class ID, **streaming wave banks** (`bgm.xwb`, 68 MB, and `voice.xwb`,
  222 MB: read from the file when a wave first plays, not loaded whole), sound
  banks that list more than 16 wave banks (the main one lists 55), and **xWMA**
  waves (music and voices), decoded with FFmpeg's WMA 2 decoder. The sound
  effects are MS ADPCM in memory, as in Persona 4 Arena.
- **Its NESiCAxLive client and I/O board** as Gouketsuji Ichizoku Matsuri's
  (`iDmacDrv32.dll`): the game runs offline ("NESiCA can't be used").
- **Code page 932**: the test menu's text is Shift-JIS.
- **Pre-transformed vertices that are not clipped by depth.** The fighters
  are drawn as screen-space quads (XYZRHW) at z = 30000 with the depth test
  off. Direct3D 9 doesn't clip such vertices, while OpenGL, Metal and Vulkan
  dropped them behind the far plane, so the fights showed only the stage. The
  generated vertex shader now clamps their z to 0-1. The fighters are 8-bit
  sprites read through a 256-colour palette by the game's own pixel shader,
  which also softens their edges.
- **Direct3D 9 details** its test menu relies on: a `Clear` that asks for the
  depth buffer while none is bound fails and clears nothing (the game clears
  that way each frame over the menu text it drew), and a fixed-function stage
  that reads a texture while none is bound passes the colour through (the
  menu's black backgrounds and white frames are drawn with the font's
  texture × colour stage and no texture).
- **Windows bits:** `CreateFileMappingA`, `RegCreateKeyExA`.
- **Faster loading.** The game unpacks its data with an LZ decompressor built without
  optimisation (0x416c50), which took most of a scene load; it is now a native routine
  (`x2n_ah3_lz`), about four times faster. Its `flashrom/bmp` folder holds 3,351 files, and
  every file it opens in a different case meant listing that folder again (Android storage
  lists slowly): the runtime now keeps each folder's listing, sorted, until the folder changes.

## Known issues

- Pauses while a scene loads: about 0.2 s at character select and 0.7 s at the start of a
  fight on macOS; in the Android app on the test tablet 0.2-0.65 s, and about 2.6 s at the
  start of a fight, which reads 77 MB from the tablet's shared storage (about 20 MB/s);
  each music track is decoded when it starts.
