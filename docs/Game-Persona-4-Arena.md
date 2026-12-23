# Persona 4 The Ultimate in Mayonaka Arena

![Persona 4 The Ultimate in Mayonaka Arena, running in typex2-recomp](images/p4u.jpg)

| | |
|---|---|
| Board | Type X2, NESiCAxLive (Atlus / Arc System Works; this build: version 1.03, 2012/9/20) |
| `games/` id | `p4u` |
| Status | **Playable** on macOS and in the Android app: attract mode with its movies, title, coin / start, character select, colour select, fights with sound, the test menu. Fights run at 60 fps on the test tablet (about 8.5 ms of game work a frame); RetroArch not tested yet. |
| Executable | `game.exe` (TeknoParrot-format dumps work) |
| Tested SHA-256 | `c05040a80dc4573dc5b6aee436175f7afffdfacf688cb10659f33c7f803d0326` (`game.exe`); see [tested executables](Game-Status.md#tested-executables) |
| Resolutions | 1280×768 (HD); 640×480 (SD: the 5:3 picture between bars) |
| Needs | its decryption key: the launcher fetches it into `TypeXmulti/txac/` ([Launcher](Launcher.md#decryption-keys)) |

## Controls

A B C D (weak and strong attack, weak and strong persona) on cabinet SHOT1-4 in a
row, as BlazBlue (the test menu's INPUT DEVICE TEST shows buttons 1-5): pads get
BlazBlue's layout and `X2_PAD` uses the numbers 1-4. The game's How to Play card
draws them A C over B D. The test menu opens with the test switch (F2, or hold
Select). [Controls](Controls.md).

## What it needed

- **XACT 3**, Microsoft's sound engine, which the game creates through COM:
  `hle/xact.c` reads the global settings, the sound banks (cues, sounds,
  tracks, wave events, variations) and the in-memory wave banks (MS ADPCM) and
  mixes the cues into the DirectSound output. The banks come in `.pac` files
  (`FPAC`: a wave bank and a sound bank each).
- **Its NESiCAxLive client** answers more than KOF 2002 UM's: each reply starts
  with a status the game checks (1 = ok), the hello carries no `card_id` (the key
  alone means a card, which leads to MSXML 4), the card state (request 0x2) gets
  "no card" (0x106), game start (0x4) gets 0x110 and the income log (0x1d) gets
  0x124 with the request's first 8 bytes echoed. The game then runs offline
  ("NESiCA can't be used"). Its scenes wait until the NESiCA task queue is empty,
  so a request without its reply leaves the screen black.
- **Its decryption key.** The character scripts and other data are TXAC
  encrypted; the key belongs to the cabinet, not to the dump. The project
  contains no key: the launcher downloads it (see above).
- **Windows bits:** `d3dx9_40.dll`, `CreateFontA` (a real font: a stand-in
  handle left `GetGlyphOutline` without one and the game threw `bad_alloc`),
  base64 in `crypt32.dll`, private font files (`AddFontResourceExA`: the game's
  Rodin and Skip fonts are not in the folder, system fonts stand in).
- **Volume textures** (`D3DXCreateVolumeTextureFromFileInMemoryEx`, a 128×128×8 DXT1
  file): some stages load one, the TV studio among them. Before volumes were
  supported the load failed and the game crashed when it used the texture, at the
  start of the stage ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).

## Known issues

- Its own fonts (FOT-NewRodinPro, FOT-Skip) are not in the dump: menu text uses
  a system font.
- XACT: RPC curves, DSP effects and music transitions are not done yet.
