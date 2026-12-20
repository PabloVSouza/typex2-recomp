# Known issues

What doesn't work yet, or works with a catch, in the current version. Each
game's page has the details; fixed issues leave this list. Found something
that isn't here? Report it in
[GitHub issues](https://github.com/PabloVSouza/typex2-recomp/issues) or on
[Discord](https://discord.gg/bEQYMsEe9A).

## Everywhere

- **Linux and Windows:** playing games there is barely tested: development
  happens on a Mac. On Windows, BlazBlue: Calamity Trigger has a player's
  report of it working
  ([#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)); the other
  games, and Linux, are untested. Reports are welcome, working or not.
- **Windows, full screen on a CRT:** with the full screen mode on Desktop,
  Chaos Breaker, Samurai Shodown: Edge of Destiny and KOF XIII flicker on a
  cabinet with an older Radeon card (OpenGL), with vsync on or off
  ([#19](https://github.com/PabloVSouza/typex2-recomp/issues/19)). The next
  version goes full screen exclusively at the desktop's mode with OpenGL on
  Windows instead of a borderless window, the likely cause; until it is
  confirmed, setting the full screen mode to the display's resolution (640x480)
  avoids it.
- **Save states** load only on the screen they were saved on, and only until
  the game is closed; none during movies. No rewind or run-ahead
  ([details](Save-States.md)).
- **RetroArch, switching games:** a closed game leaves 1-3 MB behind until
  RetroArch quits.

## Games

- **BlazBlue: Calamity Trigger:** on slower Android devices the fight start
  pauses for 0.3-0.6 s while the game loads it, mostly the game's own work
  ([details](Game-BlazBlue-CT.md#known-issues)).
- **BlazBlue: Continuum Shift:** loading pauses of up to about 230 ms on
  slower Android devices, outside fights
  ([details](Game-BlazBlue-CS.md#known-issues)).
- **The King of Fighters: Maximum Impact Regulation A:** on Android, a fight
  starts after a ~1 s load, and each next team member after 0.3-0.5 s (the
  game's own loading). Rarely, the white guard effect is drawn as a black
  shape for a moment; seen by a player on Windows with Vulkan and OpenGL,
  not reproduced yet
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12),
  [details](Game-KOF-MI-Regulation-A.md#known-issues)).
- **Samurai Shodown: Edge of Destiny** (in progress): Android runs it in
  its SD mode (640×480) to hold 60 fps; in HD (`X2_HD=1`) fights dip
  during the large animations unless `X2_SCENE_SCALE=0.75` lowers the 3D
  resolution. Movies blinked on Android
  before a renderer fix; not seen since. In arcade mode the dialogue sound of
  the cutscene after the second stage cuts out until the fight starts
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12), not
  reproduced yet)
  ([details](Game-Samurai-Shodown-EoD.md#known-issues)).
- **Super Street Fighter IV Arcade Edition:** on slower Android devices some
  stages still lose frames in fights: 1-7 late per 120 on the test tablet.
  These come from occasional 20-30 ms frames; the game thread averages
  12-13.5 ms, and the GPU 10-12.5 ms. With OpenGL (devices without
  Vulkan 1.3) a few stages run at 50-55 fps. While testing the new Vulkan
  shader compiler, one scripted attract-mode run on the test tablet froze
  during a load and another slowed down; other runs of the same build were
  fine. The cause is under investigation (it may not be the compiler): if
  it happens to you, a report helps. No link play; the opening
  movie's English audio track isn't in the game's files
  ([details](Game-SSF4-AE.md#known-issues)).
- **RetroArch on Android, two buttons at once** (SSF4's Focus Attack and
  throws): set *Settings → Input → Input Block Timeout* to 2 ms, or the
  second button arrives a frame or two late
  ([details](Android-and-RetroArch.md#the-retroarch-core)).
