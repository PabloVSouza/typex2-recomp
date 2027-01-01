<p align="center">
  <img src="launcher/icon/app-1024.png" width="160" alt="typex2-recomp: a CRT showing a triangle emblem, with an arcade stick">
</p>

<h1 align="center">typex2-recomp</h1>

<p align="center">
  Taito Type X and Type X2 arcade games, recompiled to run natively on Android and macOS.
</p>

<p align="center">
  <a href="https://x2recomp.pablosouza.dev/"><img src="https://img.shields.io/badge/docs-x2recomp.pablosouza.dev-3E63DD?logo=readthedocs&logoColor=white" alt="Documentation"></a>
  <a href="https://github.com/PabloVSouza/typex2-recomp/releases"><img src="https://img.shields.io/github/v/release/PabloVSouza/typex2-recomp?include_prereleases&label=release" alt="Latest release"></a>
  <a href="https://github.com/PabloVSouza/typex2-recomp/actions/workflows/ci.yml"><img src="https://github.com/PabloVSouza/typex2-recomp/actions/workflows/ci.yml/badge.svg" alt="CI"></a>
  <a href="https://discord.gg/bEQYMsEe9A"><img src="https://img.shields.io/badge/Discord-join-5865F2?logo=discord&logoColor=white" alt="Discord"></a>
</p>

<p align="center">
  <a href="https://github.com/sponsors/PabloVSouza"><img src="https://img.shields.io/badge/Sponsor-GitHub-EA4AAA?logo=githubsponsors&logoColor=white" alt="Sponsor on GitHub"></a>
  <a href="https://buymeacoffee.com/macboybr"><img src="https://img.shields.io/badge/Buy%20Me%20a%20Coffee-support-FFDD00?logo=buymeacoffee&logoColor=black" alt="Buy Me a Coffee"></a>
  <a href="https://app.lava.top/2529215036"><img src="https://img.shields.io/badge/lava.top-support-FF5A1F" alt="Support on lava.top"></a>
  <br><sub>Free, and staying free. <a href="#supporting-the-project">Support is optional</a>.</sub>
</p>

<p align="center">
  <b>Documentation</b> in 9 languages:
  <a href="https://x2recomp.pablosouza.dev/">English</a> ·
  <a href="https://x2recomp.pablosouza.dev/es/">Español</a> ·
  <a href="https://x2recomp.pablosouza.dev/fr/">Français</a> ·
  <a href="https://x2recomp.pablosouza.dev/pt-BR/">Português (Brasil)</a> ·
  <a href="https://x2recomp.pablosouza.dev/pt-PT/">Português (Portugal)</a> ·
  <a href="https://x2recomp.pablosouza.dev/de/">Deutsch</a> ·
  <a href="https://x2recomp.pablosouza.dev/ja/">日本語</a> ·
  <a href="https://x2recomp.pablosouza.dev/ko/">한국어</a> ·
  <a href="https://x2recomp.pablosouza.dev/zh-CN/">简体中文</a>
</p>

Taito's Type X boards are Windows PCs inside arcade cabinets, so their games
are Windows programs. typex2-recomp is **not an emulator**: it translates each
game's code ahead of time into native code for your device, and supplies
what the game expects from Windows, Direct3D, its sound and the cabinet's
controls. The result runs at full speed on a budget Android tablet.

**How it differs from TeknoParrot.** TeknoParrot (and OpenParrot) run the
original Windows game on a Windows PC, standing in for the cabinet's hardware
(I/O board, dongle, network service) around it. typex2-recomp rebuilds the
game itself: its code becomes native code for your device, and the project
supplies Windows and Direct3D too, so no Windows and no x86 processor are
needed. That's what lets these games run on an Android tablet, in RetroArch,
or on a Mac. The cost is that every game is ported one by one, so there are
far fewer of them than TeknoParrot supports; on a Windows PC, TeknoParrot
remains the broader choice. Both need your own copy of the games, and
TeknoParrot-format dumps work here.

**Bring your own games.** Nothing from the games is in this project or its
releases: you point the launcher at your own copy, and the recompiling
happens on your computer. The executables each game was tested with are listed by SHA-256 in
[tested executables](https://x2recomp.pablosouza.dev/Game-Status#tested-executables): if a game
crashes, check that yours matches.

## Screenshots

Recompiled games running on a Mac (Metal); the same games run on Android and in RetroArch.

<table>
  <tr>
    <td align="center"><a href="https://x2recomp.pablosouza.dev/Game-KOF-XII"><img src="docs/images/kof12.jpg" width="280" alt="The King of Fighters XII"></a><br><sub>The King of Fighters XII</sub></td>
    <td align="center"><a href="https://x2recomp.pablosouza.dev/Game-KOF-XIII"><img src="docs/images/kof13.jpg" width="280" alt="The King of Fighters XIII"></a><br><sub>The King of Fighters XIII</sub></td>
    <td align="center"><a href="https://x2recomp.pablosouza.dev/Game-KOF-XIII-Climax"><img src="docs/images/kof13cl.jpg" width="280" alt="The King of Fighters XIII Climax"></a><br><sub>The King of Fighters XIII Climax</sub></td>
  </tr>
  <tr>
    <td align="center"><a href="https://x2recomp.pablosouza.dev/Game-SSF4-AE"><img src="docs/images/ssf4ae.jpg" width="280" alt="Super Street Fighter IV Arcade Edition"></a><br><sub>Super Street Fighter IV Arcade Edition</sub></td>
    <td align="center"><a href="https://x2recomp.pablosouza.dev/Game-BlazBlue-CS"><img src="docs/images/bbcs.jpg" width="280" alt="BlazBlue: Continuum Shift"></a><br><sub>BlazBlue: Continuum Shift</sub></td>
    <td align="center"><a href="https://x2recomp.pablosouza.dev/Game-BlazBlue-CT"><img src="docs/images/bbct.jpg" width="280" alt="BlazBlue: Calamity Trigger"></a><br><sub>BlazBlue: Calamity Trigger</sub></td>
  </tr>
  <tr>
    <td align="center"><a href="https://x2recomp.pablosouza.dev/Game-KOF-98-UM"><img src="docs/images/kof98um.jpg" width="280" alt="The King of Fighters '98 Ultimate Match"></a><br><sub>The King of Fighters '98 Ultimate Match</sub></td>
    <td align="center"><a href="https://x2recomp.pablosouza.dev/Game-KOF-MI-Regulation-A"><img src="docs/images/kofmira.jpg" width="280" alt="KOF Maximum Impact Regulation A"></a><br><sub>KOF Maximum Impact Regulation A</sub></td>
    <td align="center"><a href="https://x2recomp.pablosouza.dev/Game-Samurai-Shodown-EoD"><img src="docs/images/sse.jpg" width="280" alt="Samurai Shodown: Edge of Destiny"></a><br><sub>Samurai Shodown: Edge of Destiny</sub></td>
  </tr>
  <tr>
    <td align="center"><a href="https://x2recomp.pablosouza.dev/Game-Gouketsuji-Matsuri"><img src="docs/images/goketsuji.jpg" width="280" alt="Gouketsuji Ichizoku Matsuri Senzo Kuyou"></a><br><sub>Gouketsuji Ichizoku Matsuri Senzo Kuyou</sub></td>
    <td align="center"><a href="https://x2recomp.pablosouza.dev/Game-KOF-2002-UM"><img src="docs/images/kof2002um.jpg" width="280" alt="The King of Fighters 2002 Unlimited Match"></a><br><sub>The King of Fighters 2002 Unlimited Match</sub></td>
    <td align="center"><a href="https://x2recomp.pablosouza.dev/Game-KOF-98-UM-FE"><img src="docs/images/kof98umfe.jpg" width="280" alt="The King of Fighters '98 Ultimate Match Final Edition"></a><br><sub>The King of Fighters '98 Ultimate Match Final Edition</sub></td>
  </tr>
  <tr>
    <td align="center"><a href="https://x2recomp.pablosouza.dev/Game-Chaos-Breaker"><img src="docs/images/chaosbreaker.jpg" width="280" alt="Chaos Breaker"></a><br><sub>Chaos Breaker</sub></td>
    <td align="center"><a href="https://x2recomp.pablosouza.dev/Game-Persona-4-Arena"><img src="docs/images/p4u.jpg" width="280" alt="Persona 4 The Ultimate in Mayonaka Arena"></a><br><sub>Persona 4 The Ultimate in Mayonaka Arena</sub></td>
    <td align="center"><a href="https://x2recomp.pablosouza.dev/Game-Arcana-Heart-3"><img src="docs/images/ah3.jpg" width="280" alt="Arcana Heart 3 LOVE MAX SIX STARS!!!!!!"></a><br><sub>Arcana Heart 3 LOVE MAX SIX STARS!!!!!!</sub></td>
  </tr>
  <tr>
    <td align="center"><a href="https://x2recomp.pablosouza.dev/Launcher"><img src="docs/images/launcher-library.jpg" width="280" alt="The launcher's library"></a><br><sub>The launcher</sub></td>
  </tr>
</table>

## Games

| Game | Android | macOS | |
|---|---|---|---|
| The King of Fighters XII | ✅ | ✅ | [page](https://x2recomp.pablosouza.dev/Game-KOF-XII) |
| The King of Fighters XIII | ✅ | ✅ | [page](https://x2recomp.pablosouza.dev/Game-KOF-XIII) |
| The King of Fighters XIII Climax | ✅ | ✅ | [page](https://x2recomp.pablosouza.dev/Game-KOF-XIII-Climax) |
| Super Street Fighter IV Arcade Edition | ✅ | ✅ | [page](https://x2recomp.pablosouza.dev/Game-SSF4-AE) |
| BlazBlue: Continuum Shift | ✅ | ✅ | [page](https://x2recomp.pablosouza.dev/Game-BlazBlue-CS) |
| BlazBlue: Calamity Trigger | ✅ | ✅ | [page](https://x2recomp.pablosouza.dev/Game-BlazBlue-CT) |
| The King of Fighters '98 Ultimate Match | ✅ | ✅ | [page](https://x2recomp.pablosouza.dev/Game-KOF-98-UM) |
| The King of Fighters Maximum Impact Regulation A | ✅ | ✅ | [page](https://x2recomp.pablosouza.dev/Game-KOF-MI-Regulation-A) |
| Samurai Shodown: Edge of Destiny | fights run, 60 fps (SD mode) | arcade runs (scripted) | [page](https://x2recomp.pablosouza.dev/Game-Samurai-Shodown-EoD) |
| Gouketsuji Ichizoku Matsuri Senzo Kuyou | ✅ | ✅ | [page](https://x2recomp.pablosouza.dev/Game-Gouketsuji-Matsuri) |
| The King of Fighters 2002 Unlimited Match | ✅ | ✅ | [page](https://x2recomp.pablosouza.dev/Game-KOF-2002-UM) |
| The King of Fighters '98 Ultimate Match Final Edition | ✅ | ✅ | [page](https://x2recomp.pablosouza.dev/Game-KOF-98-UM-FE) |
| Chaos Breaker | ✅ | ✅ | [page](https://x2recomp.pablosouza.dev/Game-Chaos-Breaker) |
| Persona 4 The Ultimate in Mayonaka Arena | ✅ | ✅ | [page](https://x2recomp.pablosouza.dev/Game-Persona-4-Arena) |
| Arcana Heart 3 LOVE MAX SIX STARS!!!!!! | fights run | fights run | [page](https://x2recomp.pablosouza.dev/Game-Arcana-Heart-3) |

✅ playable start to finish. Android is tested on a Samsung Galaxy Tab A11
(Helio G99, Mali-G57), where these games run at 60 fps. The status of every
Type X / X2 game, including the ones not supported yet:
[Game status](https://x2recomp.pablosouza.dev/Game-Status); what doesn't work yet: [Known issues](https://x2recomp.pablosouza.dev/Known-Issues).

## Platforms

- **Android:** in RetroArch (one core with all your games) or as a standalone
  app that ES-DE can launch. **Requires Vulkan 1.3** (most devices from 2022
  on, with Android 13 or later). Rendered with Vulkan,
  with on-screen touch controls when no pad is connected.
- **macOS** on Apple Silicon: games play right in the launcher, rendered with
  Metal.
- **Linux and Windows:** the launcher runs there and builds the Android
  exports, and games play in it too, but development happens on a Mac, so
  this is barely tested. On Windows, a player has played BlazBlue: Calamity
  Trigger ([#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)); the
  other games, and Linux, are untested. If you try them, please report how
  it went, working or not, in [GitHub issues](https://github.com/PabloVSouza/typex2-recomp/issues)
  or on [Discord](https://discord.gg/bEQYMsEe9A).

## Getting started

1. **Download the launcher** from the
   [releases page](https://github.com/PabloVSouza/typex2-recomp/releases):
   `.dmg` (macOS on Apple Silicon), `.AppImage` / `.deb` (Linux, glibc 2.39+, as on Ubuntu
   24.04), `.msi` / setup `.exe` or a portable `.zip` that installs nothing (Windows). The apps aren't signed yet:
   on macOS allow it once in System Settings → Privacy & Security ("Open
   Anyway"); on Windows choose SmartScreen's "More info" → "Run anyway".
2. **Add your games:** each game's folder, the one with its `game.exe`. The
   launcher recognises the game from it.
3. **Play or export:**
   - On a Mac, press Play: the launcher recompiles the game the first time
     (a few minutes), then starts it.
   - For Android, install the **Type X2 app** from the releases page and
     export **game packs** for it, or export the **RetroArch core**, with
     the games you choose; Send to device puts either on the device:
     [Android and RetroArch](https://x2recomp.pablosouza.dev/Android-and-RetroArch).

The launcher downloads the build tools it needs (clang, CMake, Ninja, the
Android NDK) into its own folder: [Launcher](https://x2recomp.pablosouza.dev/Launcher).

On an arcade cabinet or from a front end, a built game also starts without the
launcher's window, with the settings made in the launcher:
`x2-player "<game folder>"`. Settings → General → **Add to PATH** makes `x2-player` a command
on macOS, Linux and Windows ([Playing without the launcher](https://x2recomp.pablosouza.dev/Launcher#playing-without-the-launcher)).
Settings → General → Data folder → **Change…** keeps the launcher's settings and builds wherever you
like, and a `portable.txt` next to the app keeps them beside it ([The data folder](https://x2recomp.pablosouza.dev/Launcher#the-data-folder)).

## Controls

Gamepads and arcade sticks work out of the box, with a layout per game that
matches its arcade panel (four buttons for KOF and BlazBlue, six for Street
Fighter). Hold Select / Back for the game's test menu. Custom layouts and
keyboard keys: [Controls](https://x2recomp.pablosouza.dev/Controls).

Save states work in the standalone app (F5 / F7) and in RetroArch, on the
screen they were saved on, until the game is closed:
[Save states](https://x2recomp.pablosouza.dev/Save-States).

## Documentation

**[x2recomp.pablosouza.dev](https://x2recomp.pablosouza.dev/)**, in English, Spanish, French, Portuguese, German,
Japanese, Korean and Simplified Chinese (the pages live in [`docs/`](docs/)):

- [Android and RetroArch](https://x2recomp.pablosouza.dev/Android-and-RetroArch): installing the core
  and the app, ES-DE, settings.
- [Controls](https://x2recomp.pablosouza.dev/Controls) · [Launcher](https://x2recomp.pablosouza.dev/Launcher) ·
  [Game status](https://x2recomp.pablosouza.dev/Game-Status) · [Known issues](https://x2recomp.pablosouza.dev/Known-Issues) ·
  a page per game.
- For developers: [Building from source](https://x2recomp.pablosouza.dev/Building),
  [Architecture](https://x2recomp.pablosouza.dev/Architecture),
  [Porting a game](https://x2recomp.pablosouza.dev/Porting-a-Game), [Debugging](https://x2recomp.pablosouza.dev/Debugging),
  [Hardware](https://x2recomp.pablosouza.dev/Hardware), and the [progress log](https://x2recomp.pablosouza.dev/Progress-Log).

What changed in each release: [Changelog](https://x2recomp.pablosouza.dev/Changelog).

## Community and help

- **Discord:** [discord.gg/bEQYMsEe9A](https://discord.gg/bEQYMsEe9A): help in
  #support, bug reports, performance results and stick layouts.
- **Bugs and ideas:**
  [GitHub issues](https://github.com/PabloVSouza/typex2-recomp/issues).
  Please include your device, how you run it (RetroArch, the app, the
  launcher), the game, and the log.
- **Contributing:** changed something for yourself? Send it as a pull request:
  merged, it reaches every player and stays maintained with the rest. How:
  [Contributing](https://x2recomp.pablosouza.dev/Contributing).

## Supporting the project

typex2-recomp is free and always will be: every feature and every release is
for everyone, with nothing behind a paywall. If you'd like to help support its
development, you can, through any of these:

- [GitHub Sponsors](https://github.com/sponsors/PabloVSouza)
- [Buy Me a Coffee](https://buymeacoffee.com/macboybr)
- [lava.top](https://app.lava.top/2529215036)

Thank you! Bug reports, logs and test results help just as much.

## No piracy

typex2-recomp is for playing games you own. It contains no game files, and
the project never shares, requests or links to them, in issues, discussions or
on Discord. Builds or platforms that hand out games alongside this code are
not supported, and the project's name and logo may not be used with them. The
rules for forks and other projects: [Project policy](https://x2recomp.pablosouza.dev/Policy).

## Legal

typex2-recomp is an independent fan project. It is not affiliated with or
endorsed by Taito, SNK, Capcom or Arc System Works, and contains no game code
or assets (the screenshots show the games running in it). Game names and trademarks belong to their owners. Please own the
games you play.

## License

[GPL-3.0-or-later](LICENSE). It gives no rights to the project's names or logo
(GPL-3.0 section 7(e)): see [Project policy](https://x2recomp.pablosouza.dev/Policy). The libraries the builds include keep their own
licenses: [Third-party software](https://x2recomp.pablosouza.dev/Third-Party). Game files and recompiled game code
are never part of this project or its releases.
