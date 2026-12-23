# The King of Fighters XII

![The King of Fighters XII, running in typex2-recomp](images/kof12.jpg)

| | |
|---|---|
| Board | Type X2 (2009, SNK Playmore) |
| `games/` id | `kof12` |
| Status | **Playable** on macOS, the Android app and RetroArch on Android |
| Executable | `game.exe` (data in `gamediskimg.arc`, `media/`) |
| Tested SHA-256 | `507e057466fd517da90dd19e0fd741d6b630656a352e62570603127f1c8ef395` (`game.exe`); see [tested executables](Game-Status.md#tested-executables) |
| Resolutions | 1280×720 (HD); 640×480 (SD: the 16:9 picture between bars) |

## Controls

Four buttons, A B C D. On the cabinet they sit on SHOT1 (A), SHOT4 (B),
SHOT2 (C) and SHOT5 (D), not SHOT1-4, as KOF XII's I/O test shows. The
default pad is FinalBurn Neo's Neo Geo "Modern" layout, so FBNeo RetroArch
remaps work unchanged. See [Controls](Controls.md).

## What it needed

The first game of the project, so most of the runtime started here:
- Win32, D3D9, DirectSound, the JVS board on COM2 and the GL renderer.
- The "JVS Libraly 1.06" in this game sends `01 02` to node 0 at the start of
  every poll and waits for an answer (`jvs.c`).
- zlib 1.2.3 `inflate_fast` is replaced by a native routine (loading speed on
  Android).
- `tools/arc` unpacks `gamediskimg.arc` for inspection; the game reads the
  archive itself.

## Known issues

None open.
